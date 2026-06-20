// Enter a pin number to set it HIGH. Enter it again to set it LOW.
// Supports digital pins (e.g. "13") and analog pins (e.g. "A5")

int  lastPin = -1;
char buf[8];
int  bufLen = 0;

int parsePin(const char* s) {
  if (s[0] == 'A' || s[0] == 'a')
    return A0 + atoi(s + 1);
  return atoi(s);
}

void setup() {
  Serial.begin(9600);
  for (int p = 0; p <= 53; p++) pinMode(p, OUTPUT);
  for (int p = 0; p <= 15; p++) pinMode(A0 + p, OUTPUT);
  Serial.println("Enter pin number (e.g. 13 or A5) to set HIGH. Same again to set LOW.");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (bufLen > 0) {
        int pin = parsePin(buf);
        if (pin != lastPin) {
          if (lastPin >= 0) {
            digitalWrite(lastPin, LOW);
            Serial.print("Pin "); Serial.print(lastPin); Serial.println(" LOW");
          }
          digitalWrite(pin, HIGH);
          Serial.print("Pin "); Serial.print(pin); Serial.println(" HIGH");
          lastPin = pin;
        } else {
          digitalWrite(pin, LOW);
          Serial.print("Pin "); Serial.print(pin); Serial.println(" LOW");
          lastPin = -1;
        }
      }
      bufLen = 0;
      buf[0] = '\0';
    } else if (bufLen < 7) {
      buf[bufLen++] = c;
      buf[bufLen]   = '\0';
    }
  }
}
