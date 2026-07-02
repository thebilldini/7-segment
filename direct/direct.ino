// 4-digit 7-segment countdown timer — 5 minutes
// Common cathode: HIGH = segment ON
//
// Digit 0 (tens of min): A5=a  A6=b  A7=c  A8=d  A9=e  A10=f  A11=g
// Digit 1 (ones of min): 23=a  22=b  21=c  20=d  19=e  18=f   17=g  (wiring reversed)
// Digit 2 (tens of sec): 26=a  27=b  28=c  29=d  30=e  31=f   33=g  (32 skipped)
// Digit 3 (ones of sec): 46=a  48=b  49=c  50=d  51=e  52=f   53=g  (47 skipped)
//
// Serial commands (9600 baud):  s = start / pause    r = reset

const int SEG_PINS[4][7] = {
  {A11,  A6,  A7,  A8,  A9,  A10, A5},
  {17,  22,  21,  20,  19,  18,  23 },
  {33,  27,  28,  29,  30,  31,  26 },
  {53,  49,  48,  50,  51,  52,  46 },
};

// Segments in order: a, b, c, d, e, f, g
const bool SEGS[10][7] = {
  {1,1,1,1,1,1,0},  // 0
  {0,1,1,0,0,0,0},  // 1
  {1,1,0,1,1,0,1},  // 2
  {1,1,1,1,0,0,1},  // 3
  {0,1,1,0,0,1,1},  // 4
  {1,0,1,1,0,1,1},  // 5
  {1,0,1,1,1,1,1},  // 6
  {1,1,1,0,0,0,0},  // 7
  {1,1,1,1,1,1,1},  // 8
  {1,1,1,1,0,1,1},  // 9
};

#define TOTAL_MS (5UL * 60UL * 1000UL)

unsigned long endTimeMs   = 0;
unsigned long remainingMs = TOTAL_MS;
bool          running     = false;

void showDigit(int d, int n) {
  for (int s = 0; s < 7; s++)
    digitalWrite(SEG_PINS[d][s], SEGS[n][s] ? HIGH : LOW);
}

void showTime(unsigned long ms) {
  int total = (int)((ms + 999UL) / 1000UL);
  showDigit(0, (total / 60) / 10);
  showDigit(1, (total / 60) % 10);
  showDigit(2, (total % 60) / 10);
  showDigit(3, (total % 60) % 10);
}

void setup() {
  Serial.begin(9600);
  for (int d = 0; d < 4; d++)
    for (int s = 0; s < 7; s++)
      pinMode(SEG_PINS[d][s], OUTPUT);

  endTimeMs = millis() + remainingMs;
  running = true;
  showTime(remainingMs);
  Serial.println("5-minute countdown started automatically.  s=start/pause  r=reset");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's' || c == 'S') {
      if (running) {
        remainingMs = endTimeMs - millis();
        running = false;
        Serial.println("Paused.");
      } else if (remainingMs > 0) {
        endTimeMs = millis() + remainingMs;
        running = true;
        Serial.println("Running.");
      }
    } else if (c == 'r' || c == 'R') {
      remainingMs = TOTAL_MS;
      endTimeMs = millis() + remainingMs;
      running = true;
      Serial.println("Reset. Running.");
    }
  }

  if (running) {
    unsigned long now = millis();
    if (now >= endTimeMs) {
      running = false;
      remainingMs = 0;
      Serial.println("Done!");
    } else {
      remainingMs = endTimeMs - now;
    }
  }

  showTime(remainingMs);
  delay(50);
}
