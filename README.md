# AI-Powered Parking Gate

An intelligent automatic parking gate prototype using 
an ESP32-CAM, embedded machine learning, computer vision,
and a custom-designed H-bridge motor driver.

![C++](https://img.shields.io/badge/Language-C++-00599C)
![ESP32](https://img.shields.io/badge/Hardware-ESP32--CAM-red)
![PlatformIO](https://img.shields.io/badge/IDE-PlatformIO-orange)
![Edge Impulse](https://img.shields.io/badge/ML-Edge%20Impulse-blue)
![Multisim](https://img.shields.io/badge/Simulation-Multisim-green)

## Project Overview

This project integrates electronic circuit design,
embedded systems, computer vision, and machine learning
to implement an intelligent automatic parking gate.

The ESP32-CAM captures images and executes an embedded
object detection model trained using Edge Impulse.
When a car is detected with sufficient confidence
across three consecutive inference cycles, the
microcontroller activates a custom H-bridge circuit
to open the gate.

When a qualifying car detection is absent for three
consecutive cycles, the motor reverses direction
to close the gate.

## Key Features

- Embedded object detection using an ESP32-CAM.
- On-device machine learning inference.
- Custom-designed H-bridge motor driver.
- Bidirectional DC motor control.
- Automatic gate opening and closing.
- 80% vehicle detection confidence threshold.
- Consecutive detection and absence validation.
- Multiple object detection.
- Quantized INT8 machine learning model.
- Real-time serial monitor diagnostics.

## Project Demonstration

The prototype was tested using a toy car and a battery
to demonstrate automatic vehicle detection and
non-vehicle object rejection.

View the demonstration videos and serial monitor
results in the [Demo](Demo/) folder.

## System Architecture

The system consists of three primary subsystems:

1. Image acquisition and embedded machine learning.
2. Firmware-based decision-making and GPIO control.
3. Electronic motor control and mechanical actuation.

The ESP32-CAM processes captured images and sends
control signals to the custom H-bridge circuit,
which controls the direction of the DC motor.

View the system architecture diagram in
[Documentation](Documentation/).

## Hardware Design

A custom H-bridge circuit was designed to achieve
bidirectional DC motor control using discrete
electronic components.

The circuit was simulated using NI Multisim and
implemented as a physical prototype.

The H-bridge receives GPIO control signals from
the ESP32-CAM and changes the direction of current
through the DC motor to open or close the gate.

### Hardware Components

- ESP32-CAM microcontroller
- Camera module
- Switching transistors
- Resistors
- Diodes
- DC motor
- Power supply
- Breadboard and jumper wires
- Custom parking gate mechanism

View the circuit design and simulation files in
[Schematic](Schematic/).

## Software Implementation

The firmware was developed using C++ and PlatformIO
within Visual Studio Code.

### Gate Control Logic

| Parameter | Value |
|---|---|
| Detection Confidence Threshold | 80% |
| Consecutive Opening Detections | 3 |
| Consecutive Closing Absences | 3 |
| Motor Control | GPIO |
| Gate State Management | Boolean state |

The firmware continuously captures images and
evaluates object detection results.

If a car is detected with sufficient confidence,
the detection counter is incremented.

If a qualifying car detection is absent,
the absence counter is incremented.

The gate state and consecutive counters determine
whether the motor should be activated.

This approach reduces unintended gate movements
caused by inconsistent object detection.

View the software flowchart in
[Documentation](Documentation/).

## Machine Learning Model

The object detection model was developed using
Edge Impulse and trained using a custom image dataset.

### Object Classes

- Car
- Battery
- Volleyball

The model was exported as an embedded C++ library
and integrated into the PlatformIO firmware.

### Feature Extraction

Image features were analyzed using the Edge Impulse
Feature Explorer to visualize the distribution,
clustering, and separation of object classes.

### Validation Performance

| Metric | Result |
|---|---|
| F1 Score | 98.9% |
| Precision | 99% |
| Recall | 99% |
| Car Detection Rate | 98.7% |
| Battery Detection Rate | 100% |
| Volleyball Detection Rate | 100% |

### Independent Testing Performance

| Metric | Result |
|---|---|
| Testing Accuracy | 59.7% |
| F1 Score | 71% |
| Precision | 61% |
| Recall | 86% |

Both the Float32 and quantized INT8 models achieved
identical reported testing metrics on the evaluated
dataset.

The difference between validation and testing
performance highlights opportunities to improve
dataset diversity, annotation quality, and model
generalization.

### Estimated Model Resource Usage

| Parameter | Value |
|---|---|
| Model Quantization | INT8 |
| Compiler | EON Compiler (RAM Optimized) |
| Estimated Inference Time | 995 ms |
| Estimated Peak RAM Usage | 133 KB |
| Estimated Flash Usage | 81.3 KB |

View the training results, feature distribution,
and testing results in
[Machine-Learning](Machine-Learning/).

## Embedded Runtime Performance

During physical prototype testing, the ESP32-CAM
reported the following execution times through
the PlatformIO device monitor.

| Metric | Measured Value |
|---|---|
| DSP Processing | 4 ms |
| Neural Network Inference | 117 ms |
| Combined DSP and NN Time | 121 ms |

These measurements represent image processing and
neural network execution time. Camera acquisition,
motor movement, and programmed delays are not
included in the combined timing.

The serial monitor also provides detection confidence,
bounding-box coordinates, consecutive detection
counts, and gate activation status.

View the execution screenshots in [Demo](Demo/).

## Physical Prototype

The electronic circuit, ESP32-CAM, DC motor,
and mechanical parking gate were integrated
into a functional educational prototype.

The prototype demonstrates the integration of
embedded machine learning with physical
electromechanical control.

View the physical implementation in
[Prototype](Prototype/).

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
| Motor Control | Custom H-Bridge |
| Documentation | Draw.io |
| Version Control | Git and GitHub |

## Engineering Challenges

During development, several engineering challenges
were addressed:

- Designing a discrete H-bridge motor driver.
- Achieving bidirectional DC motor rotation.
- Interfacing microcontroller GPIO signals with
  the motor control circuit.
- Collecting and labeling a custom image dataset.
- Training and deploying an embedded ML model.
- Integrating the exported model into PlatformIO.
- Preventing rapid and unintended gate movements.
- Coordinating software decisions with physical
  motor operation.

## Repository Structure

```text
AI-Powered-Parking-Gate/
├── Demo/
├── Documentation/
├── Firmware/
├── Machine-Learning/
├── Prototype/
├── Schematic/
└── README.md
```

## Installation and Deployment

### Requirements

- Visual Studio Code
- PlatformIO extension
- ESP32-CAM
- Compatible ESP32 programming interface
- H-bridge motor control circuit

### Clone the Repository

```bash
git clone https://github.com/riveraagostoruben-commits/AI-Powered-Parking-Gate.git
```

Open the Firmware folder as a PlatformIO project,
review the hardware configuration, and compile
the firmware before uploading it to the ESP32-CAM.

Verify the circuit connections before connecting
the motor power supply.

## Future Improvements

- Expand and diversify the training dataset.
- Improve independent testing performance.
- Optimize object detection reliability.
- Implement PWM-based motor speed control.
- Integrate limit switches for gate position feedback.
- Implement additional obstacle detection.
- Design a custom printed circuit board.
- Evaluate the system with real vehicles.

## Disclaimer

This project was developed as an educational
engineering prototype and is not intended for
commercial or safety-critical parking gate operation.
