# smart-led-control-system

# Smart LED Control System

## Concept

The Smart LED Control System is an Arduino-based lighting project for
people who want to monitor ambient light and control LEDs.

The system has two modes. In manual mode, a joystick controls which LED
blinks, and pressing the joystick turns on all four LEDs. A potentiometer
adjusts the blinking speed. In automatic mode, all four LEDs turn on when
the light level falls below an adjustable darkness limit.

A Node-RED dashboard displays live information and allows the user to
change the operating mode and darkness limit.

## Tier

This project was developed for **Tier 2**.

It includes:

- Three input components: an LDR, a potentiometer, and a joystick.
  The joystick was not used in class.
- Two dashboard controls that send commands to Arduino: an automatic
  mode switch and an adjustable darkness limit slider.
- Two live statistics: a moving average of the last 10 light readings
  and a count of darkness events, with a reset button.
- Two dashboard pages: **Live Control** and **Statistics**.
- Custom HTML/CSS styling in a template node.

## Live statistics

The Statistics page shows:

- **Moving average light level:** the average of the last 10 readings.
  This helps the user understand the general light level without
  focusing on small fluctuations.
- **Darkness events:** the number of times the light level changes from
  above or equal to the selected limit to below it. This helps the user
  see how often the environment becomes dark.

The **Reset statistics** button clears the recorded values and the
event counter. New readings are collected immediately after resetting.

## Hardware

- Arduino board
- Four LEDs and suitable resistors
- Light-dependent resistor (LDR)
- Joystick with push button
- Potentiometer
- Breadboard
- Connecting wires
- USB cable



## Software

- Arduino IDE
- Node-RED **5.0.10**
- FlowFuse Dashboard: `@flowfuse/node-red-dashboard` **1.39.0**
- Serial port nodes: `node-red-node-serialport` **2.1.1**

The Arduino sketch does not require additional Arduino libraries.

## How to run

1. Connect the components as shown in the wiring diagram in `docs`.
2. Open the sketch in the `arduino` folder using Arduino IDE.
3. Select the correct Arduino board and COM port, then upload the sketch.
4. Close the Arduino IDE Serial Monitor so Node-RED can use the port.
5. Install the additional Node-RED packages listed in
   `node-red/installed-nodes.md`.
6. Open Node-RED and import `node-red/flows.json`.
7. Configure the serial nodes to use your Arduino's COM port at
   **9600 baud**. The project was tested with COM5, but the port may be
   different on another computer.
8. Deploy the flow and open the dashboard at
   `http://localhost:1880/dashboard`.

## How to use

### Manual mode

- Turn off the **Automatic mode** switch.
- Move the joystick to select an LED.
- Turn the potentiometer to change the blinking speed.
- Press the joystick button to turn on all four LEDs.

### Automatic mode

- Turn on the **Automatic mode** switch.
- Use the **Darkness limit** slider to adjust the threshold.
- When the light reading falls below the limit, all four LEDs turn on.
- When the light reading rises more than 50 units above the limit, the
  LEDs turn off. This margin prevents flickering near the threshold.

### Statistics

- Open the **Statistics** page in the dashboard.
- Check the moving average and darkness event counter.
- Press **Reset statistics** to clear the data.

After Arduino is restarted, it starts in manual mode. If the dashboard
switch still appears to be on, switch it off and on again.

## Process and reflection

We planned to create a simple lighting system with manual and automatic
control and a dashboard for monitoring ambient light.

During development, we connected the sensors and LEDs to Arduino,
created a Node-RED flow, and added dashboard controls and live
statistics.

One problem occurred when some Node-RED functions still used Spanish
field names after the Arduino data was changed to English. We solved it
by matching the names in both places, for example `light` and `limit`.
We also fixed the limit command so that both Arduino and Node-RED use
`LIMIT:`.

Another issue was that the dashboard switch could still show automatic
mode after Arduino had restarted in manual mode. Switching it off and on
again resynchronised the mode.

In a future version, we would automatically synchronise the dashboard
switch with Arduino after a restart.

### Sources and tools

- Arduino IDE
- Node-RED and FlowFuse Dashboard
- GitHub
- ChatGPT, used for guidance, troubleshooting and documentation
