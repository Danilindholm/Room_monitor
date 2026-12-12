#Room monitor

#Concept 
A room monitor that measures temperature, humidity, light level and IR inputs from a remote using sensors connected to an Arduino. It displays live readings and statistics on a Node-RED dashboard. It also includes a buzzer alarm that warns when temperature goes above a set threshold.

#Tier
Tier 2
-A clear creative concept: what is the object, who uses it, why does the data matter?
-At least 2 different sensors (measuring inputs) from the kit.
-At least 1 output or actuator on the Arduino that reacts to the sensor data (LED, buzzer, servo, LCD …).
-Arduino sends data over serial.
-Node-RED validates and splits incoming messages if need be; malformed messages are ignored, not shown.
-Dashboard shows each sensor in real time with at least one chart (history) and one gauge or level indicator.
-At least 2 live statistics in Node-RED, e.g. minimum, maximum, average over the last N readings.
-At least 1 threshold alert on the dashboard (notification, colour change …).
-For one analog sensor, show the raw value (0–1023) next to the converted value and explain the conversion.
-Clean, commented Arduino code using functions (no single 300-line loop()).
-At least 3 input components, including at least 1 we did not use in class (e.g. joystick, IR remote, tilt switch, stepper …).
-Two-way communication: at least 2 dashboard controls that change something on the Arduino (button, switch, slider, text input → servo position, fan on/off, LCD message, mode change).
-Adjustable thresholds from the dashboard instead of hard-coded values.
-Richer live statistics, at least 2 of: rolling/moving average, rate of change or trend arrow (rising/falling/stable), number of threshold events, time spent above a threshold, min/max with timestamp. Include a reset button.
-Dashboard structured over at least 2 pages or tabs with a clear purpose each (e.g. live view, statistics, settings).
-Custom styling with HTML/CSS in a template node (your own colours, layout or widget), consistent with your concept.

#Live statistics
-Temperature: Useful to improve comfortability in the room, when to turn on/off the heating.
-Humidity: Useful to know for comfortability, if its too high you can correct it by open a window.
-Light level: Useful for checking brightness before sleeping. Also useful for knowing when natural light levels are too low for reading and and artifial light is needed.

#Bibliography
https://docs.arduino.cc/language-reference/#functions
