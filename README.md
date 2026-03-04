-> STM32 FreeRTOS PIR Motion Detection



Embedded firmware project demonstrating real-time motion detection using STM32 and FreeRTOS with UART logging.



This project is implemented using bare-metal register programming (no HAL) and demonstrates RTOS task scheduling in embedded systems.



Author: Dhairya Modi



---



-> Project Overview



This firmware detects motion using a PIR sensor and performs two real-time actions:



1\. Logs motion events to a PC terminal using UART

2\. Controls an LED indicator



The system uses FreeRTOS tasks to separate responsibilities and demonstrate multitasking in embedded firmware.



---



-> Hardware Used



\- STM32F4 Development Board

\- PIR Motion Sensor (HC-SR501)

\- LED

\- USB to Serial (for UART monitoring)



---



-> Hardware Connections



| Component | STM32 Pin |

|----------|-----------|

| PIR Sensor OUT | PA0 |

| LED | PA5 |

| UART TX | PA2 |

| UART RX | PA3 |



---



-> Software Architecture



Two FreeRTOS tasks are used.



->-> MotionTask

Responsible for:



\- Reading PIR sensor

\- Detecting motion

\- Sending UART message



Runs every 200 ms



-> LedTask

Responsible for:



\- Turning LED ON/OFF based on motion



Runs every 50 ms



---



-> UART Output Example



When motion is detected:
Motion Detected



This output can be seen using PuTTY / Serial Terminal.



Recommended UART settings:

Baudrate : 115200

Data bits: 8

Stop bits: 1

Parity : None





---



-> Key Embedded Concepts Demonstrated



\- Bare-metal STM32 programming

\- Direct register configuration

\- FreeRTOS task scheduling

\- Inter-task communication using shared flags

\- UART communication

\- GPIO control

\- Real-time event detection



---



-> Why This Project Matters



This project demonstrates skills required for \*\*embedded / firmware engineering roles\*\*:



\- RTOS based firmware design

\- Hardware interfacing

\- Peripheral configuration

\- Debugging embedded systems

\- Writing efficient low-level C code



---



-> Future Improvements



Possible upgrades:



\- Replace global flag with \*\*RTOS Queue\*\*

\- Use \*\*interrupt-based PIR detection\*\*

\- Add \*\*power saving modes\*\*

\- Add \*\*multiple sensors\*\*

\- Implement \*\*RTOS mutex protection\*\*



---



\# License



MIT License





