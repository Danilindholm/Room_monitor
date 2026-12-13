# Room monitor

# Concept 
-A room monitor that measures temperature, humidity and light levels and displays the data in an understandable way. It alerts the user when the temperature goes above a selected
 threshold. The readings can help someone improve their room’s comfort by deciding when to adjust the heating, open a window or turn on a light. 
 It can be used by anyone who wants to keep track of their room’s conditions.

# Tier
Tier 2
- [x] A clear creative concept: what is the object, who uses it, why does the data matter? 
- [x] At least 2 different sensors (measuring inputs) from the kit.
- [x] At least 1 output or actuator on the Arduino that reacts to the sensor data (LED, buzzer, servo, LCD …).
- [x] Arduino sends data over serial.
- [x] Node-RED validates and splits incoming messages if need be; malformed messages are ignored, not shown.
- [x] Dashboard shows each sensor in real time with at least one chart (history) and one gauge or level indicator.
- [x] At least 2 live statistics in Node-RED, e.g. minimum, maximum, average over the last N readings.
- [x] At least 1 threshold alert on the dashboard (notification, colour change …).
- [x] For one analog sensor, show the raw value (0–1023) next to the converted value and explain the conversion.
- [x] Clean, commented Arduino code using functions (no single 300-line loop()).
- [x] At least 3 input components, including at least 1 we did not use in class (e.g. joystick, IR remote, tilt switch, stepper …). 
- [x] Two-way communication: at least 2 dashboard controls that change something on the Arduino (button, switch, slider, text input → servo position, fan on/off, LCD message, mode change).
- [x] Adjustable thresholds from the dashboard instead of hard-coded values.
- [x] Richer live statistics, at least 2 of: rolling/moving average, rate of change or trend arrow (rising/falling/stable), number of threshold events, time spent above a threshold, min/max with timestamp. Include a reset button.
- [x] Dashboard structured over at least 2 pages or tabs with a clear purpose each (e.g. live view, statistics, settings).
- [x] Custom styling with HTML/CSS in a template node (your own colours, layout or widget), consistent with your concept.

# Live statistics
- Humidity: Useful to know for comfortability, if its too high you can correct it by open a window.
- Light level: Useful for checking brightness before sleeping. Also useful for knowing when natural light levels are too low for reading and artificial light is needed.
- Temperature: Useful to improve comfortability in the room, when to turn on/off the heating.
- Minimum and maximum temperature with date and hour: Useful to track to see how the heating is working, can be used to optimize heating use and save up money.
- Average temperature:  Useful to see general temperature changes over the last 10 minutes. Can help the user to decide if they need to adjust the heating.

# How to run it
1. Connect the 	Arduino by USB.
2. Install these Arduino libraries using the Arduino IDE:
   - DHT sensor library by Adafruit
   - Adafruit Unified Sensor
   - IRremote
3. Open the sketch in the Arduino IDE and select the port in the tool settings, for my setup I'm using COM3. Then upload the sketch to the Arduino.
4. Start Node-RED and install these packages:
   - node-red-dashboard
   - node-red-node-serialport
5. Import flows.json from the /node-red folder
6. In the serial node settings, select the Arduino's COM port and set the baud rate to 9600. Deploy the flow.
7. Open http://localhost:1880/ui/ in a browser.

# Process and reflection
My starting plan was something similar to what assignment ended up as, my initial idea used the motor and the fan instead of the alarm, but, after setting up L293D motor driver and 
seeing that it was quite bulky I decided to skip the fan in favour of the alarm which is much easier both to install and transport.

The setting up of the breadboard and the Arduino was not hard in my case as the set up is quite simple using 2 sensors showed in class and the IR receiver and alarm not being difficult
to install.

The coding of the sketch was a bit confusing at the beginning as I don't have experience in neither the IDE, C++ nor Arduino but with the available documentation and the help of
AI tools I'm quite satisfied with what I currently have.

Starting with Node-RED I thought capturing my ideas would be way harder than it was because I had never work with a low code nor flow tool, but, as I started using it I realized it is
very intuitive and using custom HTML, CSS and JavaScript, which contrary to C++, I have some experience with, was easy too. I'm happy with how my dashboard turned out,
it obviously can be improved, there is a big latency between the Arduino getting its data and it showing on the page, and probably the dashboard design can be better and more 
appealing to the common user, but, web design is not one of my passions and not a thing I'm good at, so I'm satisfied with my end result.

My biggest problem while doing this assignment was coding the IR receiver as I've never worked with something like this and when I made it work I had a couple problems.
At first, the receiver detected signals that were not recognised. I fixed this by checking the protocol and ignoring signals marked as unknown. 
I also had a problem with the alarm toggling repeatedly when I held a button. I fixed this by checking the repeat flag and ignoring repeat signals.

Overall I've created something simple, but my goal was doing something that I would like to use with the components that are available in the Arduino kit and, I think I have
succeeded in that aspect as this is a tool I'd use daily.

If I did this project again I'd try to improve the communication delay if possible and look up information about web design so I can improve it.

# Sources and tools
- ChatGPT: used to help debug compilation errors, develop and get ideas for parts of the Arduino code, Node-RED flow, validation and custom dashboard widgets.
- https://arduino-irremote.github.io/Arduino-IRremote/
- https://docs.arduino.cc/language-reference/#functions
- https://avrdudes.github.io/avr-libc/avr-libc-user-manual-1.8.1/group__avr__stdlib.html?
- https://flows.nodered.org/node/node-red-dashboard?utm_source=chatgpt.com