// Segment pins (a, b, c, d, e, f, g)
const int segPins[7] = {2, 3, 4, 5, 6, 7, 8};
// Digit common cathode pins (digit 1-4, left to right)
const int digitPins[4] = {9, 10, 11, 12};
#define BUTTON_PIN 13
#define DP_PIN A0  // Decimal point cathode pin
// Segment encoding for 0-9 (segments a-g)
const byte digits[10] = {
  0b0111111, // 0
  0b0000110, // 1
  0b1011011, // 2
  0b1001111, // 3
  0b1100110, // 4
  0b1101101, // 5
  0b1111101, // 6
  0b0000111, // 7
  0b1111111, // 8
  0b1101111  // 9
};
unsigned long startTime = 0;
unsigned long elapsedTime = 0;
bool running = false;
bool lastButtonState = LOW;
void showDigit(int digit, int position) {
  // Turn off all digits
for (int i = 0; i < 4; i++) {
digitalWrite(digitPins[i], HIGH); // HIGH = off for common cathode
  }
  // Set segments
  byte encoding = digits[digit];
for (int i = 0; i < 7; i++) {
digitalWrite(segPins[i], (encoding >> i) & 1);
  }
  // Drive DP cathode LOW only on digit 2 to complete the circuit
  // On all other digits, drive HIGH to block it
digitalWrite(DP_PIN, position == 1 ? HIGH : LOW);
  // Turn on the correct digit
digitalWrite(digitPins[position], LOW); // LOW = on for common cathode
delayMicroseconds(2000);
}
void displayTime(unsigned long ms) {
unsigned long centiseconds = ms / 10;
int d1 = (centiseconds / 1000) % 10; // Tens of seconds
int d2 = (centiseconds / 100) % 10;  // Seconds
int d3 = (centiseconds / 10) % 10;   // Tenths
int d4 = centiseconds % 10;          // Centiseconds
showDigit(d1, 0);
showDigit(d2, 1); // DP lights up here
showDigit(d3, 2);
showDigit(d4, 3);
}
void setup() {
for (int i = 0; i < 7; i++) pinMode(segPins[i], OUTPUT);
for (int i = 0; i < 4; i++) {
pinMode(digitPins[i], OUTPUT);
digitalWrite(digitPins[i], HIGH); // All digits off initially
  }
pinMode(BUTTON_PIN, INPUT);
pinMode(DP_PIN, OUTPUT);
digitalWrite(DP_PIN, LOW); // DP off initially
}
void loop() {
bool buttonState = digitalRead(BUTTON_PIN);
if (buttonState == HIGH && lastButtonState == LOW) {
if (!running) {
      startTime = millis() - elapsedTime;
      running = true;
    } else {
      elapsedTime = millis() - startTime;
      running = false;
    }
  }
  lastButtonState = buttonState;
if (running) {
    elapsedTime = millis() - startTime;
if (elapsedTime >= 99990) {
      elapsedTime = 99990;
      running = false;
    }
  }
displayTime(elapsedTime);
}
