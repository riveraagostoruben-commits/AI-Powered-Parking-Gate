#pragma once
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

class Gate{

        private: 
        bool initialized = false;
        int gpiopin_open;
        int gpiopin_close;
        SemaphoreHandle_t gateSemaphore = nullptr;

           
        public:
        Gate(int gpiopin_open = -1, int gpiopin_close = -1): gpiopin_open(gpiopin_open),gpiopin_close(gpiopin_close){}

        void begin() {
            if(gpiopin_open == -1 || gpiopin_close == -1 || gpiopin_close == gpiopin_open){
                if(gpiopin_open == -1){
                    Serial.println("Specify Pin to Open Gate");
                }
                if(gpiopin_close == -1){
                    Serial.println("Specify Pin to Close Gate");
                }
                if(gpiopin_close == gpiopin_open){
                    Serial.println("Use seperate pins for opening and closing");
                }
            
                return;
            }
        pinMode(gpiopin_open, OUTPUT);
        pinMode(gpiopin_close, OUTPUT);

        digitalWrite(gpiopin_open, LOW);
        digitalWrite(gpiopin_close, LOW);
        gateSemaphore = xSemaphoreCreateBinary();
        if (gateSemaphore == nullptr) {
            Serial.println("Semaphore creation failed");
            return;
        }
        xSemaphoreGive(gateSemaphore);
        initialized = true;
        }

        void opengate(){
           if (initialized != true){
            Serial.println("Gate not Initialized");
            return;
           }
           //portMAX_Delay- waits until semaphore becomes available
           //pdTRUE checks if the task succesfully acquired the semaphore
           if (xSemaphoreTake(gateSemaphore, portMAX_DELAY) == pdTRUE){
            digitalWrite(gpiopin_close, LOW);
            digitalWrite(gpiopin_open, HIGH);
            
            Serial.println("Gate Opening");
            delay(190);
            
            digitalWrite(gpiopin_open, LOW);
            delay(100);
            xSemaphoreGive(gateSemaphore);
           }
           
        }
        void closegate(){
          if (initialized != true){
            Serial.println("Gate not Initialized");
            return;
           }
        if (xSemaphoreTake(gateSemaphore, portMAX_DELAY) == pdTRUE){
            digitalWrite(gpiopin_open, LOW);
            digitalWrite(gpiopin_close, HIGH);

            Serial.println("Gate Closing");
            delay(290);
           
            digitalWrite(gpiopin_close, LOW);
            delay(100);
            xSemaphoreGive(gateSemaphore);
        }
        }

    

};
