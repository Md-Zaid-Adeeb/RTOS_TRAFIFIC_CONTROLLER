# RTOS Based Smart Traffic Controller

A traffic light simulation built using FreeRTOS on Arduino Mega, done as part of my embedded systems learning.

## About

This project simulates a traffic signal system where two tasks run at the same time using FreeRTOS instead of a normal single loop:

1. **Traffic Light Task** - handles the Red, Green, Yellow light sequence
2. **Pedestrian Task** - keeps checking if the pedestrian button is pressed

When someone presses the pedestrian button, it sends a request using a FreeRTOS Queue to the traffic light task, which then gives a "Walk" signal safely without messing up the light sequence.

I built this to understand basic RTOS concepts like tasks, task priority, queues, and delays (vTaskDelay) instead of just using delay() in a normal Arduino sketch.

## Components Used

- Arduino Mega
- 3 LEDs (Red, Yellow, Green) for traffic light
- 1 LED for pedestrian walk signal
- 1 push button for pedestrian request
- Resistors, jumper wires, breadboard

Simulated and tested on Wokwi (wokwi.com) before trying on actual hardware.

## Pin Connections

| Component | Pin |
|---|---|
| Red LED | 8 |
| Yellow LED | 9 |
| Green LED | 10 |
| Pedestrian LED | 11 |
| Push Button | 2 |

## RTOS Concepts Used

- Multiple tasks running together (multitasking)
- Task priority (traffic light task has higher priority than pedestrian task)
- Queue for sending data between tasks
- Semaphore (mutex) to avoid conflict when both tasks try to print to Serial monitor at the same time
- vTaskDelay instead of delay() so other tasks can run

## How to Run

**On Wokwi:**
1. Create new Arduino Mega project on wokwi.com
2. Paste the code from `src/traffic_controller.ino`
3. Add the Arduino_FreeRTOS library
4. Connect LEDs and button as per pin table above
5. Run the simulation

**On real Arduino Mega:**
1. Install Arduino_FreeRTOS library from Library Manager
2. Wire the circuit as shown above
3. Upload the code
4. Open Serial Monitor (9600 baud) to see task logs

## What I Learned

This was my first time working with an RTOS instead of plain Arduino code. Learned how tasks run concurrently, how to avoid conflicts between tasks using semaphores, and how queues help tasks communicate safely.

## Things I want to add later

- Countdown timer display for each light
- Use interrupt instead of polling for the button
- Add more traffic junctions

## About Me

MD ZAID ADEEB
B.Tech ECE student, learning embedded systems

- LinkedIn: linkedin.com/in/md-zaid-adeeb-38b667287
- Email: md.zaidadeeb2003@gmail.com

## License

This project is under the MIT License - free to use, just keep my name in the credits. See LICENSE file for full details.
