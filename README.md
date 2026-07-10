# Audi-Matrix-Headlight-Simulation

This project simulates an adaptive Audi Matrix Headlight system using an ESP32-CAM and an STM32F103 microcontroller  
The ESP32-CAM runs an object detection model trained with Edge Impulse to detect vehicles. It then sends the detected vehicle x-coordinate to the STM32 through UART. The STM32 uses this coordinate to control the corresponding LED zone and simulate headlight masking behavior

## Overview

The project focuses on combining embedded AI vision on ESP32-CAM with STM32-based LED zone control using UART communication and STM32 HAL

## Main features:

- Detect vehicles using an Edge Impulse object detection model on ESP32-CAM
- Capture camera frames and run continuous inference on ESP32-CAM
- Extract the x-coordinate from the detected vehicle bounding box
- Send detected vehicle coordinate from ESP32-CAM to STM32 through UART
- Send a predefined `nodata` value when no valid vehicle is detected
- Receive UART data on STM32 using `HAL_UART_Receive_IT()`
- Map received coordinates to 8 LED zones
- Temporarily turn off the corresponding LED zone for 500 ms
- Restore the LED zone automatically using non-blocking timing with `HAL_GetTick()`

## Hardware

- ESP32-CAM AI Thinker
- STM32F103 microcontroller
- 8 LEDs
- UART connection between ESP32-CAM and STM32
- UART - TTL for PC communications

## Tools

- Edge Impulse
- Arduino IDE
- STM32CubeIDE
- STM32 HAL
- Visual Studio Code
- Hercules

## Command Format

| Data | Description |
|---|---|
| `0 - 96` | Valid x-coordinate range used for LED zone mapping |
| `200` | No valid vehicle detected |

## UART Feedback

The ESP32-CAM sends the detected vehicle x-coordinate as a raw byte through UART

- `0 - 96`: detected vehicle x-coordinate
- `200`: no valid vehicle detected

Since the coordinate is transmitted as a raw byte, Hercules may display the response in HEX format

## Demo Video
Drive: https://drive.google.com/drive/u/1/folders/1Bg6Y7V8NmcueUnkSE32l2WKGzQtju8EU

## What I Learned

- Deploying an Edge Impulse object detection model on ESP32-CAM
- Capturing and preprocessing camera images on an embedded device
- Reading object detection bounding box results
- Sending raw coordinate data through UART
- UART communication between ESP32-CAM and STM32
- UART interrupt reception using STM32 HAL
- Mapping vision data to LED zone control logic
- GPIO-based LED matrix control
- Non-blocking timing using `HAL_GetTick()`
- Basic working principle of adaptive matrix headlight systems
