// ============================================
// SMART LED CONTROL SYSTEM
// ============================================

// Input pins
const int xAxis = A0;
const int yAxis = A1;
const int joystickButton = 2;
const int ldr = A2;
const int potentiometer = A3;

// LED pins
const int ledUp = 12;
const int ledRight = 13;
const int ledDown = 10;
const int ledLeft = 8;

// false = manual, true = automatic
bool automaticMode = false;

// Initial darkness threshold
// It can be changed from Node-RED
int lightThreshold = 300;

// Margin to prevent flickering near the threshold
const int lightMargin = 50;
bool isDark = false;

// Blinking control
unsigned long lastBlinkChange = 0;
bool blinkState = false;

// Data transmission control
unsigned long lastDataSent = 0;
const unsigned long sendInterval = 500;

// Commands received from Node-RED
String command = "";

// ============================================
// SETUP
// ============================================

void setup() {
  pinMode(ledUp, OUTPUT);
  pinMode(ledRight, OUTPUT);
  pinMode(ledDown, OUTPUT);
  pinMode(ledLeft, OUTPUT);

  pinMode(joystickButton, INPUT_PULLUP);

  Serial.begin(9600);
}

// ============================================
// LOOP
// ============================================

void loop() {
  // Read the sensors
  int xValue = analogRead(xAxis);
  int yValue = analogRead(yAxis);
  int lightValue = analogRead(ldr);
  int potentiometerValue = analogRead(potentiometer);
  bool buttonPressed = digitalRead(joystickButton) == LOW;

  // Check whether Node-RED has sent a command
  readCommands();

  // Detect darkness using a margin
  if (lightValue < lightThreshold) {
    isDark = true;
  } else if (lightValue > lightThreshold + lightMargin) {
    isDark = false;
  }

  // The potentiometer adjusts the blinking interval
  // From 100 to 1000 milliseconds
  int blinkInterval = map(
    potentiometerValue,
    0, 1023,
    100, 1000
  );

  if (automaticMode) {
    // AUTOMATIC MODE: the LDR controls all four LEDs
    setAllLeds(isDark);

  } else {
    // MANUAL MODE
    if (buttonPressed) {
      // Pressing the joystick turns on all four LEDs
      setAllLeds(true);

    } else {
      // Control the blinking speed
      unsigned long now = millis();

      if (now - lastBlinkChange >= blinkInterval) {
        lastBlinkChange = now;
        blinkState = !blinkState;
      }

      // The joystick selects which LED blinks
      digitalWrite(ledUp, blinkState && yValue > 800);
      digitalWrite(ledRight, blinkState && xValue > 800);
      digitalWrite(ledDown, blinkState && yValue < 200);
      digitalWrite(ledLeft, blinkState && xValue < 200);
    }
  }

  // Send data to Node-RED every half second
  if (millis() - lastDataSent >= sendInterval) {
    lastDataSent = millis();

    sendJSONData(
      lightValue,
      potentiometerValue,
      blinkInterval,
      xValue,
      yValue,
      buttonPressed
    );
  }
}

// ============================================
// TURN ALL LEDS ON OR OFF
// ============================================

void setAllLeds(bool state) {
  digitalWrite(ledUp, state);
  digitalWrite(ledRight, state);
  digitalWrite(ledDown, state);
  digitalWrite(ledLeft, state);
}

// ============================================
// SEND DATA IN JSON FORMAT
// ============================================

void sendJSONData(
  int light,
  int potentiometerReading,
  int interval,
  int x,
  int y,
  bool button
) {
  Serial.print("{\"light\":");
  Serial.print(light);

  Serial.print(",\"potentiometer\":");
  Serial.print(potentiometerReading);

  Serial.print(",\"interval\":");
  Serial.print(interval);

  Serial.print(",\"x\":");
  Serial.print(x);

  Serial.print(",\"y\":");
  Serial.print(y);

  Serial.print(",\"button\":");
  Serial.print(button ? "true" : "false");

  Serial.print(",\"mode\":\"");
  Serial.print(automaticMode ? "automatic" : "manual");

  Serial.print("\",\"limit\":");
  Serial.print(lightThreshold);

  Serial.println("}");
}

// ============================================
// RECEIVE COMMANDS FROM NODE-RED
// ============================================

void readCommands() {
  while (Serial.available() > 0) {
    char character = Serial.read();

    if (character == '\n') {
      command.trim();

      if (command == "MANUAL") {
        automaticMode = false;

      } else if (command == "AUTO") {
        automaticMode = true;

      } else if (command.startsWith("LIMIT:")) {
        String textValue = command.substring(6);
        bool isNumber = textValue.length() > 0;

        for (unsigned int i = 0; i < textValue.length(); i++) {
          if (!isDigit(textValue.charAt(i))) {
            isNumber = false;
          }
        }

        if (isNumber) {
          int newThreshold = textValue.toInt();

          // Leave space for the margin of 50
          if (newThreshold >= 0 && newThreshold <= 973) {
            lightThreshold = newThreshold;
          }
        }
      }

      command = "";

    } else if (character != '\r') {
      if (command.length() < 40) {
        command += character;
      } else {
        command = "";
      }
    }
  }
}