#include <DHT.h>
#include <IRremote.hpp>
#include <stdlib.h>
#include <string.h>
#define DHTPIN 2
#define DHTTYPE DHT11
#define LIGHTPIN A0
#define IRPIN 4
#define BUZZERPIN 5

DHT dht(DHTPIN, DHTTYPE);

//Time between sensor and component Readings
const unsigned long readingInterval = 2000;
unsigned long previousReadingTime = 0;

// Global variables
float humidity = NAN;
float temperature = NAN;
int lightValue = 0;
float lightPercent = 0;
float temperatureThreshold = 27.0;
bool buzzerEnabled = true;
bool buzzerSounding = false;

// Holds an incoming threshold command from Node-RED.
char serialBuffer[32];
byte serialIndex = 0;
bool serialOverflow = false;

//Initializing
void setup() {
  Serial.begin(9600);

  setupSensors();
  setupComponents();
}

//Repeat this functions
void loop() {
  unsigned long currentTime = millis();

  if(currentTime - previousReadingTime >= readingInterval) {
    previousReadingTime = currentTime;

      readSensors();
      updateBuzzer();
      printReadings();
  }
  checkRemote();
  checkSerialCommands();
}

//Setting up the sensors
void setupSensors() {
  dht.begin();

  pinMode(LIGHTPIN, INPUT);

  IrReceiver.begin(IRPIN);
}

//Setting up the components
void setupComponents() {
  pinMode(BUZZERPIN, OUTPUT);
  digitalWrite(BUZZERPIN, LOW);
}

//Function that repeats every two seconds to get humidity, temperature and light
void readSensors() {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();

  lightValue = analogRead(LIGHTPIN);
  lightPercent = 100.0 - (lightValue / 1023.0 * 100.0);
}

//Function that checks the input received from the IR Remote
void checkRemote() {
  if (IrReceiver.decode()) {
    //checks if the signals comes from the remote, otherwise ignore
    if (IrReceiver.decodedIRData.protocol != UNKNOWN) {
      long command = IrReceiver.decodedIRData.command;
      //checks what button was pressed and it only allows the first press to change the buzzer status
      if (command == 0x45 && !(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
        buzzerEnabled = !buzzerEnabled;
        updateBuzzer();
      }
    }

    IrReceiver.resume();
  }
}
//checks temperataure and if its currently allowed to make sounds
void updateBuzzer() {
  buzzerSounding =
    buzzerEnabled &&
    !isnan(temperature) &&
    temperature > temperatureThreshold;

  digitalWrite(BUZZERPIN, buzzerSounding ? HIGH : LOW);
}

//Prints various values on console to check if everything is working
void printReadings() {
  // Don't send a sensor message if the DHT reading failed.
  if (isnan(temperature) || isnan(humidity)) {
    return;
  }

  // Send one complete JSON object followed by a new line.
  Serial.print("{\"temperature\":");
  Serial.print(temperature);

  Serial.print(",\"humidity\":");
  Serial.print(humidity);

  Serial.print(",\"lightRaw\":");
  Serial.print(lightValue);

  Serial.print(",\"lightPercent\":");
  Serial.print(lightPercent);

  Serial.print(",\"alarmEnabled\":");
  Serial.print(buzzerEnabled ? "true" : "false");

  Serial.print(",\"buzzerSounding\":");
  Serial.print(buzzerSounding ? "true" : "false");

  Serial.print(",\"threshold\":");
  Serial.print(temperatureThreshold);

  Serial.println("}");
}

// Receive commands without waiting for a complete line.
void checkSerialCommands() {
  while (Serial.available() > 0) {
    char incoming = Serial.read();

    if (incoming == '\n') {
      if (!serialOverflow) {
        serialBuffer[serialIndex] = '\0';
        processSerialCommand(serialBuffer);
      }

      serialIndex = 0;
      serialOverflow = false;
    }
    else if (incoming != '\r') {
      if (serialIndex < sizeof(serialBuffer) - 1 && !serialOverflow) {
        serialBuffer[serialIndex++] = incoming;
      }
      else {
        // Ignore a command that is too long.
        serialOverflow = true;
      }
    }
  }
}

// Accept commands such as T:27
void processSerialCommand(char command[]) {
  // Enable the alarm when Node-RED sends A:1.
  if (strcmp(command, "A:1") == 0) {
    buzzerEnabled = true;
    updateBuzzer();
    return;
  }

  // Disable the alarm when Node-RED sends A:0.
  if (strcmp(command, "A:0") == 0) {
    buzzerEnabled = false;
    updateBuzzer();
    return;
  }

  // Continue only if this is a temperature command.
  if (command[0] != 'T' || command[1] != ':') {
    return;
  }

  char *endPointer;
  float newThreshold = strtod(command + 2, &endPointer);

  // Reject invalid thresholds.
  if (endPointer == command + 2 ||
      *endPointer != '\0' ||
      isnan(newThreshold) ||
      newThreshold < 10 ||
      newThreshold > 40) {
    return;
  }

  temperatureThreshold = newThreshold;
  updateBuzzer();
}