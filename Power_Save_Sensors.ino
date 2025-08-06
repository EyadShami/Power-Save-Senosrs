const byte PIN_SWITCH = 3;   // switch
const byte PIN_PIR = 2;    	 // PIR motion sensor
const byte PIN_TMP = A5;     // TMP sensor
const byte PIN_LED = 13;   	 // status LED

const float TEMP_LIMIT_C        = 50.0;    // C threshold
const unsigned long MOTION_TIME = 5000;    // ms LED stays on after motion
unsigned long lastMotionMs = 0;            // remembers last motion time

void setup()
{
  pinMode(PIN_SWITCH, INPUT_PULLUP);  // open = HIGH, closed = LOW
  pinMode(PIN_PIR,    INPUT);
  pinMode(PIN_LED,    OUTPUT);
}

void loop()
{
  //  Master switch: if OFF, we do nothing
  bool Enabled = (digitalRead(PIN_SWITCH) == LOW);  // switch closed / enabled
  if (!Enabled) {
    digitalWrite(PIN_LED, LOW);
    return;  		// skip the rest of this loop
  }

  // Motion handling
  if (digitalRead(PIN_PIR) == HIGH) { // motion just detected
    lastMotionMs = millis();          // reset 1.5-second timer
  }
  bool motionActive = (millis() - lastMotionMs) < MOTION_TIME;

  // Temperature reading
  int   raw = analogRead(PIN_TMP);      	 // 0-1023
  float voltage = raw * (5.0 / 1023.0);      // volts
  float tempC = (voltage - 0.50) * 100.0;    // °C
  bool  hot = tempC >= TEMP_LIMIT_C;

  // LED state
  bool ledOn = hot || motionActive;
  digitalWrite(PIN_LED, ledOn ? HIGH : LOW);
}
