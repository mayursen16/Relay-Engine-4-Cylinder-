// PINS ARE SET FOR ESP8266 CHANGE IF YOU ARE USIMG DIFFERENT MCU 
//ACTIVE LOW RELAY IS USED 
// USING THIS FOR LONG TIME CAN DAMAGE THE RELAYS
// Mayur sen https://github.com/mayursen16/Relay-Engine-4-Cylinder-


const int relayPins[4] = {D1, D2, D3, D4}; // Relays
const int buttonPin = D5;

// -------- ENGINE STATE --------
bool engineRunning = false;
int firingOrder[4] = {0, 2, 3, 1}; // ENGINE CYLINDER FIREING ORDER CHANGE IF YOU LIKE DIFFERENT SOUND
int stepIndex = 0;

// -------- TIMING --------
int baseDelay = 250;   // Starting crank speed
int minDelay = 90;     // Idle speed
float accelFactor = 0.985; // Change this if you want fast accelration 

// Diesel pulse shaping
int pulseWidth = 25;   // Relay ON time (diesel knock)
int jitterRange = 15;  // Random fire like diesel engine 

// Button debounce
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const int debounceDelay = 50;

// Timing control (non-blocking)
unsigned long lastFireTime = 0;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH); // OFF (active LOW)
  }

  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(115200);
}

void loop() {
  handleButton();

  if (engineRunning) {
    runDieselEngine();
  }
}

// -------- BUTTON --------
void handleButton() {
  bool reading = digitalRead(buttonPin);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading == LOW && lastButtonState == HIGH) {
      engineRunning = !engineRunning;

      if (engineRunning) {
        Serial.println("Engine START");
        baseDelay = 250; // reset crank
      } else {
        Serial.println("Engine STOP");
        stopAllRelays();
      }
    }
  }

  lastButtonState = reading;
}

// -------- DIESEL ENGINE LOGIC --------
void runDieselEngine() {
  unsigned long currentTime = millis();

  // Add diesel-like jitter
  int jitter = random(-jitterRange, jitterRange);
  int currentDelay = baseDelay + jitter;

  if (currentTime - lastFireTime >= currentDelay) {
    lastFireTime = currentTime;

    // Turn OFF all relays
    stopAllRelays();

    int relayIndex = firingOrder[stepIndex];

    // Fire relay (diesel knock)
    digitalWrite(relayPins[relayIndex], LOW);

    delayMicroseconds(pulseWidth * 1000); // short sharp pulse

    digitalWrite(relayPins[relayIndex], HIGH);

    // Next cylinder
    stepIndex++;
    if (stepIndex >= 4) stepIndex = 0;

    // Smooth acceleration (crank → idle)
    if (baseDelay > minDelay) {
      baseDelay *= accelFactor;
    }

    Serial.print("Fire: ");
    Serial.print(relayIndex + 1);
    Serial.print(" Delay: ");
    Serial.println(currentDelay);
  }
}

// -------- STOP ALL --------
void stopAllRelays() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(relayPins[i], HIGH);
  }
}