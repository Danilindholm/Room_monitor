#include <DHT.h>
#include <IRremote.hpp>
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
//checks if its allowed to make sounds and if temperature is above threshold
void updateBuzzer() {
  buzzerSounding =
    buzzerEnabled &&
    !isnan(temperature) &&
    temperature > temperatureThreshold;

  digitalWrite(BUZZERPIN, buzzerSounding ? HIGH : LOW);
}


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
  // Check whether a message from Node-RED is available.
  if (Serial.available() > 0) {

    // Read text until the newline that marks the end.
    String command = Serial.readStringUntil('\n');

    // Remove spaces and line-ending characters around the command.
    command.trim();

    // Pass the command to the processing function.
    processSerialCommand(command);
  }
}

void processSerialCommand(String command) {
  // Enable the alarm.
  if (command == "A:1") {
    buzzerEnabled = true;
    updateBuzzer();
    return;
  }

  // Disable the alarm.
  if (command == "A:0") {
    buzzerEnabled = false;
    updateBuzzer();
    return;
  }

  // A threshold command must contain exactly four characters,
  // for example: T:27
  if (command.length() != 4 ||
      command[0] != 'T' ||
      command[1] != ':' ||
      command[2] < '0' || command[2] > '9' ||
      command[3] < '0' || command[3] > '9') {
    return;
  }

  // Convert the two digit characters into a number.
  int newThreshold =
    (command[2] - '0') * 10 +
    (command[3] - '0');

  // Accept only temperatures from 10 to 40 °C.
  if (newThreshold < 10 || newThreshold > 40) {
    return;
  }

  temperatureThreshold = newThreshold;
  updateBuzzer();
}