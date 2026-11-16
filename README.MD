#Room monitor

#Concept 
A room monitor that measures temperature, humidity, CO2 levels and light level, it will show live readings and statistics that picks up from sensors on a Node-RED dashboard and include wake up alarm.

#Tier
Tier 2
-At least 3 input components, including at least 1 we did not use in class (e.g. joystick, IR remote, tilt switch, stepper …).
-Two-way communication: at least 2 dashboard controls that change something on the Arduino (button, switch, slider, text input → servo position, fan on/off, LCD message, mode change).
-Adjustable thresholds from the dashboard instead of hard-coded values.
-Richer live statistics, at least 2 of: rolling/moving average, rate of change or trend arrow (rising/falling/stable), number of threshold events, time spent above a threshold, min/max with timestamp. Include a reset button.
-Dashboard structured over at least 2 pages or tabs with a clear purpose each (e.g. live view, statistics, settings).
-Custom styling with HTML/CSS in a template node (your own colours, layout or widget), consistent with your concept.

#Live statistics
-Temperature: Usefull to know to controlate the temperature, know if you want to open the window or turn on or off the heating.
-Humidity: Usefull to know for comfortability, if its too high you can correct it open a window.
-Light level: Usefull to know before sleeping as it will affect it, it is also usefull for knowing when natural light levels are too low for reading and and artifial light is needed.
-CO2 levels: Usefull to know to measure general air quality, helps to know when to open the windows and ventilate.