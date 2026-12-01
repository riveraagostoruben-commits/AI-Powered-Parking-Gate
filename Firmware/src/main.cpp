#include <Arduino.h>
#include "esp_camera.h"
#include "img_converters.h"
#include "esp_heap_caps.h"
#include <cartry5_inferencing.h>
#include "edge-impulse-sdk/dsp/image/image.hpp"
#include "motor_gate.h"



#define CAMERA_MODEL_ESP32S3_EYE
#include "camera_pins.h"

static constexpr int CAMERA_WIDTH = 320;
static constexpr int CAMERA_HEIGHT = 240;
static constexpr size_t RGB_BUFFER_SIZE = CAMERA_WIDTH * CAMERA_HEIGHT * 3;
static uint8_t *rgb_buffer = nullptr;
static bool camera_ready = false;

static int get_image_data(size_t offset, size_t length, float *out_ptr) {
    size_t pixel = offset * 3;
    for (size_t i = 0; i < length; i++, pixel += 3) {
       
        out_ptr[i] = (rgb_buffer[pixel + 2] << 16) |
                     (rgb_buffer[pixel + 1] << 8) |
                      rgb_buffer[pixel];
    }
    return 0;
}
Gate gate(14,21);
bool gateopen = false;
int openCounter = 0;
int closeCounter = 0;

const int maxOpenCounter = 3;
const int maxCloseCounter = 3;

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("ESP32-S3 Edge Impulse cartry5 detection");
    Serial.printf("PSRAM: %s\n", psramFound() ? "YES" : "NO");
    Serial.printf("Model input: %d x %d\n", EI_CLASSIFIER_INPUT_WIDTH, EI_CLASSIFIER_INPUT_HEIGHT);

    if (!psramFound()) {
        Serial.println("ERROR: PSRAM not available. Check platformio.ini");
        return;
    }

    rgb_buffer = (uint8_t *)heap_caps_malloc(RGB_BUFFER_SIZE, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!rgb_buffer) {
        Serial.println("ERROR: Could not allocate RGB buffer in PSRAM");
        return;
    }

    camera_config_t config = {};
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 10000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 15;
    config.fb_count = 1;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK) {
        Serial.printf("ERROR: Camera init failed: 0x%x\n", err);
        return;
    }
    camera_ready = true;
    Serial.println("Camera ready. Running inference...");
  
    if(camera_ready == true){
    gate.begin();
    }
}

void loop() {
    if (!camera_ready || !rgb_buffer) {
        delay(1000);
        return;
    }

    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
        Serial.println("ERROR: No camera frame");
        delay(1000);
        return;
    }
    bool ok = fmt2rgb888(fb->buf, fb->len, PIXFORMAT_JPEG, rgb_buffer);
    esp_camera_fb_return(fb);
    if (!ok) {
        Serial.println("ERROR: JPEG to RGB conversion failed");
        delay(1000);
        return;
    }

    
    ei::image::processing::crop_and_interpolate_rgb888(
        rgb_buffer, CAMERA_WIDTH, CAMERA_HEIGHT,
        rgb_buffer, EI_CLASSIFIER_INPUT_WIDTH, EI_CLASSIFIER_INPUT_HEIGHT);

    ei::signal_t signal;
    signal.total_length = EI_CLASSIFIER_INPUT_WIDTH * EI_CLASSIFIER_INPUT_HEIGHT;
    signal.get_data = get_image_data;

    ei_impulse_result_t result = {};
    EI_IMPULSE_ERROR error = run_classifier(&signal, &result, false);
    if (error != EI_IMPULSE_OK) {
        Serial.printf("ERROR: inference returned %d\n", (int)error);
        delay(1000);
        return;
    }
    bool cardetected = false;
    bool carpresent = false;
    Serial.printf("Inference: DSP %d ms, NN %d ms\n", result.timing.dsp, result.timing.classification);
    for (size_t i = 0; i < result.bounding_boxes_count; ++i) {
        const auto &bb = result.bounding_boxes[i];
        if (bb.value < 0.5f) continue;
        Serial.printf("DETECTED %s: %.1f%%, x=%u y=%u w=%u h=%u\n",
            bb.label, bb.value * 100.0f,
            (unsigned)bb.x, (unsigned)bb.y, (unsigned)bb.width, (unsigned)bb.height);
    
    if (strcmp(bb.label, "car") == 0) {
    if (bb.value >= 0.80f) {
        cardetected = true;
    }
    if (bb.value >= 0.50f) {
        carpresent = true;
            }
        }
    }
   
if (!gateopen) {

    if (cardetected) {
        openCounter++;

        Serial.printf("Car detected: %d/%d\n",
                      openCounter, maxOpenCounter);
    }
    else {
        openCounter = 0;
    }

    if (openCounter >= maxOpenCounter) {
        gate.opengate();
        gateopen = true;

        openCounter = 0;
        closeCounter = 0;
    }
}


else {

    if (!carpresent) {
        closeCounter++;

        Serial.printf("No car detected: %d/%d\n",
                      closeCounter, maxCloseCounter);
    }
    else {
        closeCounter = 0;
    }

    if (closeCounter >= maxCloseCounter) {
        gate.closegate();
        gateopen = false;

        closeCounter = 0;
        openCounter = 0;
    }
}

Serial.println("---");
delay(500);

}