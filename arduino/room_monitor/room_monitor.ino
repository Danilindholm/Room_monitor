#include <DHT.h>
#include <IRremote.hpp>
#define DHTPIN 2
#define DHTTYPE DHT11
#define LIGHTPIN A0
#define IRPIN 4
#define BUZZERPIN 5

DHT dht(DHTPIN, DHTTYPE);

//Time between sensor Readings
const unsigned long readingInterval = 2000;
unsigned long previousReadingTime = 0;

// Global variables
float humidity = NAN;
float temperature = NAN;
int lightValue = 0;
float lightPercent = 0;
float temperatureThreshold = 20.0;
bool buzzerEnabled = true;

void setup() {
  Serial.begin(9600);

  setupSensors();
  setupComponents();
}

void loop() {
  unsigned long currentTime = millis();

  if(currentTime - previousReadingTime >= readingInterval) {
    previousReadingTime = currentTime;

      readSensors();
      updateBuzzer();
      printReadings();
  }
  checkRemote();
}

void setupSensors() {
  dht.begin();

  pinMode(LIGHTPIN, INPUT);

  IrReceiver.begin(IRPIN);
}

void setupComponents() {
  pinMode(BUZZERPIN, OUTPUT);
  digitalWrite(BUZZERPIN, LOW);
}

void readSensors() {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();

  lightValue = analogRead(LIGHTPIN);
  lightPercent = 100.0 - (lightValue / 1023.0 * 100.0);
}

void checkRemote() {
  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.protocol != UNKNOWN) {
      long command = IrReceiver.decodedIRData.command;

      if (command == 0x45 && !(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
        buzzerEnabled = !buzzerEnabled;
        updateBuzzer();
      }

      // Show the code of the button that was pressed.
      Serial.println(command, HEX);
    }

    IrReceiver.resume();
  }
}

void updateBuzzer() {
  if (buzzerEnabled &&
      !isnan(temperature) &&
      temperature > temperatureThreshold) {
    digitalWrite(BUZZERPIN, HIGH);
  } else {
    digitalWrite(BUZZERPIN, LOW);
  }
}

void printReadings() {
  if (isnan(humidity) || isnan(temperature)) {
    Serial.print("DHT sensor reading failed");
  } else {
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print(" %\t");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C");
  }

  Serial.print("\tLight raw: ");
  Serial.print(lightValue);

  Serial.print("\tLight: ");
  Serial.print(lightPercent);
  Serial.println(" %");
}