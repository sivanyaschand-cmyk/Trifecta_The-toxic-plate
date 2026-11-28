# Project Submission

## 1. Team details

- **Team name: Trifecta**
- **Team leader:Sivanya S Chand**
- **Team members:Mohammed Anshad, Parvathi Raj**
- **College / institution: TKM College of Engineering**
- **Contact email or phone (team leader):sivanyaschand@gmail.com**

## 2. Project overview

- **Project title:The Judgemental Platter (The Toxic Plate)**
- **Problem statement:Conventional food plates provide no interactive or entertaining experience during meals. People may become distracted while eating or forget that their food is getting cold.**
- **Proposed solution: An interactive smart food plate that combines sensors, motor control, a servo-operated lid, an OLED display and humorous audio responses to create an entertaining dining experience.**
- **Who benefits from this project?: Families, children, food enthusiasts and people interested in interactive technology and smart devices.**


## 3. Technical details

- **Hardware / components used:Arduino UNO, HC-SR04 Ultrasonic Sensor, DHT22 Temperature and Humidity Sensor, Servo Motor, L298N Motor Driver, Four DC Gear Motors, OLED Display, Breadboard, Jumper Wires and External Power Supply.**
- **Software / programming languages / frameworks used: Arduino IDE, Embedded C/C++, Python, Pygame and PySerial.**
- **Sensors, boards, or modules used:Arduino UNO, HC-SR04, DHT22, Servo Motor, L298N Motor Driver and I2C OLED Display.**
- **Communication protocols / connectivity (if any): I2C communication between Arduino UNO and OLED display, GPIO-based sensor interfacing and USB Serial communication between Arduino UNO and the laptop.**

## 4. Implementation

- **The Judgemental Platter is an interactive smart food plate controlled by an Arduino UNO. It integrates ultrasonic sensing, temperature monitoring, motor control, a servo-operated lid and external audio playback.**

-**The system operates automatically without separate operating modes** 
**Main working principles:**

1. **Hand Detection: The HC-SR04 ultrasonic sensor detects an approaching hand. When the hand comes within a predefined distance, the servo closes the lid and the L298N motor driver activates the four DC motors to move the plate for a predefined duration. The motors then stop and the lid opens again.**

2. **Temperature Monitoring: The DHT22 sensor monitors temperature. Whenever the measured temperature decreases by 5°C, the system triggers a humorous reminder audio.**

3. **Audio Responses: Python and Pygame are used to play different humorous Malayalam audio dialogues at predefined time intervals and in response to sensor events.**

4. **OLED Display: The OLED displays temperature readings, system status and funny messages.**

-**The Arduino UNO acts as the central controller, while the laptop handles audio playback through USB Serial communication.**


## 5. Setup and usage
**Requirements: Arduino UNO,
HC-SR04 Ultrasonic Sensor,
DHT22 Temperature and Humidity Sensor,
Servo Motor, L298N Motor Driver
Four DC Gear Motors
I2C OLED Display
Laptop with Arduino IDE and Python Pygame and PySerial libraries MP3 audio files
 Suitable external power supplies**

**Setup instructions:**

**Assemble the hardware components according to the circuit diagram.
 Connect the ultrasonic sensor, DHT22 and OLED display to the Arduino UNO.
 Connect the servo motor and L298N motor driver.
 Upload the Arduino program using Arduino IDE.
 Install Python, Pygame and PySerial on the laptop.
 Store the MP3 audio files in the project's audio folder.
 Connect the Arduino UNO to the laptop through USB.
 Run the Python audio program.
 Test ultrasonic detection, servo movement, motor operation, temperature monitoring, OLED display and audio responses.**


## 6. Demo

- **Demo video link (if available):https://drive.google.com/drive/folders/1_Isf7cwVuslo-KifvkznJJ6MgvoGeyTi**
- **Photos / screenshots:** Add them to the `media/` folder.
- **Circuit diagram / CAD / block diagram:** Add files to the `hardware/` folder.

## 7. Challenges and future improvements

- **Challenges faced:Integrating multiple hardware components, coordinating ultrasonic detection with servo and motor movement, monitoring temperature accurately, managing power requirements and integrating Python-based audio playback.**
- **How you addressed them:Tested individual components separately, used the Arduino UNO as a central controller, integrated a dedicated motor driver and established USB Serial communication with Python.**
- **What would you improve next?: Improve the mechanical design, introduce standalone audio playback without requiring a laptop, add more interactive dialogues, improve temperature sensing and enhance the movement mechanism.**

## 8. Credits and references
- **Arduino Documentation: https://docs.arduino.cc/**
- **Python Documentation: https://docs.python.org/3/**
- **Pygame Documentation: https://www.pygame.org/docs/**
- **PySerial Documentation: https://pyserial.readthedocs.io/**
- **Adafruit GFX Library.**
- **Adafruit SSD1306 Library.**
- **DHT Sensor Library by Adafruit.**
- **HC-SR04 Ultrasonic Sensor documentation.**
- **L298N Motor Driver documentation.**
- **Servo Library documentation.**

## 9. Declaration

**We declare that The Judgemental Platter is an original project developed by our team. All third-party libraries, tutorials, documentation and external resources used during the development of this project have been appropriately acknowledged.**


- **Team leader name:Sivanya S Chand**
- **Date:29.11.2026**
