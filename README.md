# AI-Powered Parking Gate

An embedded computer vision and motor control prototype that uses an ESP32-CAM, an Edge Impulse object detection model, and a custom MOSFET H-bridge to automate a miniature parking gate.

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C)
![ESP32-CAM](https://img.shields.io/badge/Hardware-ESP32--CAM-red)
![PlatformIO](https://img.shields.io/badge/Development-PlatformIO-orange)
![Edge Impulse](https://img.shields.io/badge/Machine%20Learning-Edge%20Impulse-blue)
![Multisim](https://img.shields.io/badge/Simulation-NI%20Multisim-green)

## Project Overview

This project combines electronics, embedded systems, machine learning, and electromechanical control. The ESP32-CAM captures images and performs object detection locally.

When a car is detected with at least 80% confidence for three consecutive inference cycles, the firmware commands the H-bridge to open the gate. After three consecutive cycles without a qualifying car detection, the firmware commands the gate to close.

## Project Demonstration

<p align="center">
  <img src="Demo/Car_Test_gif.gif" width="480" alt="Car detection and parking gate demonstration">
</p>

- [Full Car Test Video (MOV)](Demo/Car_Test.MOV)
- [Battery Rejection Test Video (MP4)](Demo/Battery%20Test.mp4)

## Key Features

- On-device object detection with a quantized INT8 model.
- Custom MOSFET H-bridge for bidirectional motor control.
- 80% confidence threshold and consecutive detection validation.
- Automatic opening and closing with software gate-state tracking.
- Detection of multiple objects within the camera's field of view.
- Serial diagnostics reporting confidence, bounding boxes, counters, and execution times.

## System Architecture

![System Architecture](Documentation/System_Architecture.drawio.png)

The ESP32-CAM captures and processes images, executes the trained model, and evaluates detection results.

GPIO signals control the H-bridge, which changes the direction of current through the DC motor to actuate the gate.

## Hardware Design

The motor driver was designed using discrete switching components and simulated in NI Multisim before physical implementation.

### H-Bridge Schematic

![H-Bridge Circuit](Schematic/H-Bridge%20Circuit.png)

[Download Multisim Schematic](Schematic/Final%20Desing_Mosfets.ms14%20%28Security%20copy%29)

### Hardware Components

| Component | Function |
|---|---|
| ESP32-CAM | Image acquisition, inference and GPIO control |
| Camera module | Captures objects in the detection area |
| MOSFETs | Bidirectional motor switching |
| Resistors and diodes | Switching support and circuit protection |
| DC motor | Gate actuation |
| Power supply | Electrical power |
| Breadboard and jumper wires | Circuit assembly |
| Custom gate enclosure | Mechanical prototype |

### Physical Circuit

<p align="center">
  <img src="Prototype/Circuit.jpeg" width="70%" alt="Physical circuit">
</p>

| Circuit Top View | Alternate Top View |
|---|---|
| ![Circuit Top View](Prototype/Circuit_Top_View.jpeg) | ![Alternate Circuit Top View](Prototype/Circuit_Top_View2.jpeg) |

| ESP32-CAM Connections | Motor Assembly |
|---|---|
| ![ESP32 Cable Connections](Prototype/ESP32_Cable_Connections.jpeg) | ![Motor Assembly](Prototype/DC_Servo_Motor.jpeg) |

### Complete Prototype

| Front View | Complete Gate |
|---|---|
| ![Front of Gate](Prototype/Front_of_Gate.jpeg) | ![Full Gate](Prototype/Full_Gate.jpeg) |

## Software Implementation

The firmware was developed in C++ using PlatformIO and Visual Studio Code.

<p align="center">
  <img src="Documentation/Software_Flowchart.drawio.png" width="550" alt="Software flowchart">
</p>

### Gate Control Logic

| Parameter | Value |
|---|---|
| Car Detection Confidence | 80% |
| Consecutive Detections to Open | 3 |
| Consecutive Absences to Close | 3 |
| Motor Control | GPIO signals |
| Gate State | Software-tracked open/closed state |

The consecutive detection and absence counters reduce gate movements caused by isolated or inconsistent predictions.

[View Firmware Source Code](Firmware/)

## Machine Learning

The object detection model was developed using Edge Impulse and exported as an embedded C++ library for integration with the ESP32-CAM firmware.

### Dataset

The model recognizes three object classes:

- Car
- Battery
- Volleyball

The repository contains training and testing images along with bounding-box annotation files.

| Repository Dataset | Image Files | Distribution |
|---|---:|---:|
| Training | 1,058 | 76.2% |
| Testing | 331 | 23.8% |
| Total | 1,389 | 100% |

These counts reflect image files in the repository, not necessarily unique captures or the exact final training-run sample counts.

| Data Distribution | Dataset Split |
|---|---|
| ![Data Distribution](Machine-Learning/Training_Results/Data_Distribution.png) | ![Dataset Split](Machine-Learning/Training_Results/Dataset_Split.png) |

### Dataset Files

- [Training Dataset and Annotations](Machine-Learning/Dataset_Samples/training/)
- [Testing Dataset and Annotations](Machine-Learning/Dataset_Samples/testing/)

### Impulse Design

![Impulse Design](Machine-Learning/Training_Results/Impulse_Design.png)

### Feature Extraction

The Feature Explorer visualizes the distribution and overlap of extracted image features across the three object classes.

![Feature Explorer](Machine-Learning/Training_Results/Feature_Explorer.png)

Edge Impulse reports the following estimated image processing performance:

| Parameter | Result |
|---|---|
| Processing Time | 15 ms |
| Peak RAM Usage | 4 KB |

### Validation and Testing Results

| Metric | Validation (INT8) | Testing (INT8) |
|---|---:|---:|
| F1 Score | 98.9% | 71% |
| Precision (Non-Background) | 99% | 61% |
| Recall (Non-Background) | 99% | 86% |
| Accuracy | Not Reported | 59.7% |

#### Validation Performance

![Model Performance](Machine-Learning/Training_Results/Model_Performance.png)

#### Testing Performance

![Model Testing](Machine-Learning/Training_Results/Model_Testing.png)

The Float32 and INT8 versions achieved identical reported testing metrics, indicating that quantization preserved detection performance on the evaluated dataset.

The gap between validation and testing performance highlights opportunities to improve dataset diversity, annotation quality, and model generalization.

### Estimated Model Resource Usage

| Parameter | Edge Impulse Estimate |
|---|---|
| Quantization | INT8 |
| Compiler | EON Compiler (RAM Optimized) |
| Neural Network Inference | 995 ms |
| Peak RAM Usage | 133 KB |
| Flash Usage | 81.3 KB |

## Embedded Runtime Performance

The PlatformIO device monitor reported the following execution times during physical prototype testing.

| Metric | Observed Time |
|---|---:|
| DSP Processing | 4 ms |
| Neural Network Inference | 117 ms |
| Combined DSP and Neural Network | 121 ms |

These are observed processing times from the serial monitor, not end-to-end gate response times. Camera acquisition, programmed delays, and motor movement are excluded.

Edge Impulse estimates and measured timings may reflect different target configurations.

### Automatic Gate Opening

The firmware records three consecutive qualifying car detections before issuing the opening command.

![Gate Opening Serial Monitor](Demo/VS_Code_Device_Monitor_Gate_Opening.png)

### Automatic Gate Closing

The firmware records three consecutive cycles without a qualifying car detection before issuing the closing command.

![Gate Closing Serial Monitor](Demo/VS_Code_Device_Monitor_Gate_Closing.png)

## Technologies Used

| Category | Technology |
|---|---|
| Microcontroller | ESP32-CAM |
| Programming Language | C++ |
| Development Environment | Visual Studio Code |
| Embedded Development | PlatformIO |
| Machine Learning | Edge Impulse |
| Computer Vision | Object Detection |
| Circuit Simulation | NI Multisim |
| Motor Control | Custom MOSFET H-Bridge |
| Documentation | Draw.io |
| Version Control | Git and GitHub |

## Repository Structure

```text
AI-Powered-Parking-Gate/
├── Demo/
│   ├── Videos
│   ├── GIF
│   └── Serial Monitor Screenshots
├── Documentation/
│   ├── System_Architecture.drawio.png
│   └── Software_Flowchart.drawio.png
├── Firmware/
│   ├── include/
│   ├── lib/
│   ├── src/
│   ├── test/
│   └── platformio.ini
├── Machine-Learning/
│   ├── Dataset_Samples/
│   │   ├── training/
│   │   └── testing/
│   └── Training_Results/
├── Prototype/
├── Schematic/
└── README.md
```

## Build and Deployment

### Requirements

- Visual Studio Code
- PlatformIO extension
- ESP32-CAM
- Compatible ESP32 programming interface
- Custom H-bridge motor control circuit

### Clone the Repository

```bash
git clone https://github.com/riveraagostoruben-commits/AI-Powered-Parking-Gate.git
```

### Firmware Deployment

1. Open the `Firmware` directory as a PlatformIO project.
2. Review `platformio.ini`, board settings, GPIO assignments, and dependencies.
3. Build the firmware using PlatformIO.
4. Upload the firmware to the ESP32-CAM using a compatible programming interface.
5. Verify the motor-driver wiring and switching behavior before connecting motor power.
6. Open the PlatformIO device monitor to observe object detection results and gate activation.

## Engineering Challenges

During development, several engineering challenges were addressed:

- Designing and troubleshooting a discrete bidirectional motor driver.
- Achieving bidirectional DC motor rotation.
- Interfacing microcontroller GPIO signals with switching transistors.
- Collecting and annotating a custom object detection dataset.
- Training and deploying an embedded machine learning model.
- Integrating the exported machine learning model into PlatformIO.
- Reducing unintended gate movements using consecutive detection logic.
- Coordinating computer vision decisions with physical motor actuation.
- Evaluating machine learning performance and embedded resource usage.

## Future Improvements

- Improve dataset diversity and verify annotations.
- Improve held-out testing performance.
- Evaluate the system using real vehicles.
- Integrate limit switches for gate position feedback.
- Implement independent obstacle detection.
- Implement PWM-based motor speed control.
- Improve circuit protection.
- Develop a custom printed circuit board (PCB).
- Improve the mechanical design of the parking gate.

## Disclaimer

This project was developed as an educational miniature parking gate prototype and is not intended for commercial or safety-critical operation.

A real installation requires independent safety sensors, obstruction protection, and appropriate electrical and mechanical safeguards.
