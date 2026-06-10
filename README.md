<div align="center">

# SMART GLOVES

###Assistive Communication System for Speech and Hearing Impaired Individuals

<img src="https://img.shields.io/badge/Status-Under%20Development-orange?style=for-the-badge">
<img src="https://img.shields.io/badge/Platform-Arduino-blue?style=for-the-badge">
<img src="https://img.shields.io/badge/Python-Supported-green?style=for-the-badge">
<img src="https://img.shields.io/badge/IoT-Project-red?style=for-the-badge">

<br>

*Helping people communicate through gestures, haptic feedback, and intelligent wearable technology.*

</div>

---

##About The Project

SMART GLOVES is an assistive communication system designed primarily for individuals who have difficulty speaking or hearing.

The project combines wearable sensors, motion tracking, vibration-based feedback, and audio output to create an intuitive communication experience.

Instead of generating feedback for every detected word, the system focuses on predefined important keywords such as:

* Help
* Water
* Coffee
* Emergency
* Stop
* Attention

This approach prevents vibration overload and allows users to quickly recognize meaningful notifications.

---

##  Main Objectives

Assist speech-impaired individuals

Assist hearing-impaired individuals

Enable gesture-based communication

Provide haptic feedback through vibrations

Convert gestures into audio output

Support future AI-based gesture recognition

---

## Hardware Used

<table>
<tr>
<th>Component</th>
<th>Purpose</th>
</tr>

<tr>
<td>Flex Sensors</td>
<td>Detect finger bending and hand gestures</td>
</tr>

<tr>
<td>MPU6050</td>
<td>Detect hand tilt, acceleration, and movement</td>
</tr>

<tr>
<td>Vibration Motor</td>
<td>Provide haptic feedback notifications</td>
</tr>

<tr>
<td>DF Mini Player</td>
<td>Generate voice output</td>
</tr>

<tr>
<td>Microcontroller</td>
<td>Process sensor inputs and control outputs</td>
</tr>

</table>

---

## How It Works

```text
Hand Gesture
      ↓
Flex Sensors Read Data
      ↓
MPU6050 Captures Motion
      ↓
Microcontroller Processes Data
      ↓
Gesture Recognition
      ↓
┌─────────────────────┐
│ Audio Output        │
│ Haptic Feedback     │
└─────────────────────┘
```

---

#  Installation Guide

## Step 1 — Select Version

Choose one of the following:

### Machine Learning Version

Suitable for advanced gesture recognition.

### Non-Machine Learning Version

Suitable for beginners and quick deployment.

---

## Step 2 — Upload Firmware

1. Open the selected `.ino` file.
2. Install all required Arduino libraries.
3. Select your board and COM port.
4. Upload the firmware.

---

## Step 3 — Assemble Hardware

Collect all required components:

* Flex Sensors
* MPU6050
* Vibration Motor
* DF Mini Player
* Speaker
* Microcontroller
* Power Supply

---

## Step 4 — Build Circuit

Follow the provided circuit diagram carefully.

```md
![Circuit Diagram](Circuit/circuit.png)
```

---

##  Testing Using Computer Speaker

If you do not want to use the DF Mini Player during testing:

### Procedure

1. Connect the microcontroller through USB.
2. Open the Voice System folder.
3. Open the Python script.
4. Locate the COM Port configuration.
5. Replace it with your device COM Port.
6. Save and run the script.

The system will now play audio through your computer speakers.

---

##  Haptic Feedback System

The vibration motor is designed to notify users only when specific predefined keywords are detected.

### Example Keywords

| Keyword   | Action           |
| --------- | ---------------- |
| Help      | Vibration        |
| Coffee    | Vibration        |
| Water     | Vibration        |
| Emergency | Strong Vibration |

This design prevents continuous vibrations and improves usability.

---

## Repository Structure

```text
SMART_GLOVES
│
├── Arduino
├── Hardware
├── Circuit
├── Audio_System
├── Python_Code
├── Documentation
└── README.md
```

---

## Future Development

* AI Gesture Recognition
* Wireless Communication
* Mobile Application
* Real-Time Translation
* Cloud Connectivity
* Healthcare Dashboard
* Smart Rehabilitation Features

---

<div align="center">

