# Smart-Traffic-Management-System

**Overview**

The Smart Traffic Management System is an Embedded Systems project developed using the LPC1768 ARM Cortex-M3 microcontroller. The system uses IR sensors to detect vehicle density and dynamically adjusts traffic signal timing to improve traffic flow and reduce waiting time.

**Features**

- Vehicle density detection using IR sensors
- Dynamic traffic signal timing
- LCD display for signal status and countdown timer
- Buzzer alerts during signal transitions
- Efficient traffic management based on real-time traffic conditions

**Hardware Requirements**

- LPC1768 ARM Cortex-M3 Microcontroller
- IR Sensors
- 16x2 LCD Display
- LEDs (Red, Yellow, Green)
- Buzzer
- Power Supply

**Software Requirements**
- Embedded C
- Keil uVision
- Flash Magic

**Working Principle**

1. IR sensors detect the presence of vehicles on each road.
2. If traffic is detected, the green signal duration is increased.
3. If no traffic is detected, a shorter green signal duration is assigned.
4. The LCD displays the current signal status and remaining time.
5. The buzzer provides alerts before signal transitions.

**Project Flow**
- Road 1 Green → Road 2 Orange → Road 2 Green → Road 3 Orange → Road 3 Green → Repeat
- Signal timing changes dynamically based on vehicle density.

**Future Enhancements**

- Ambulance Priority System
- IoT-Based Traffic Monitoring
- GSM Notification System
- AI-Based Traffic Prediction

**Technologies Used**

- Embedded C
- LPC1768
- ARM Cortex-M3
- IR Sensors
- LCD Interfacing
- GPIO Programming

**Author**

AKKULAYAPALLE SAJITH
Postgraduate Student | Embedded Systems Enthusiast
