#include <LiquidCrystal.h>

// Initialize the LCD (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Potentiometer pins for each finger
int fingerPins[5] = {A0, A1, A2, A3, A4};
int fingerValues[5];
int binaryValues[5];

void setup() {
  lcd.begin(16, 2);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Gesture: ");

  // Read and convert analog values to binary (0 or 1)
  for (int i = 0; i < 5; i++) {
    fingerValues[i] = analogRead(fingerPins[i]);
    // Threshold to determine 0 or 1
    binaryValues[i] = (fingerValues[i] > 500) ? 1 : 0;
    lcd.print(binaryValues[i]);
  }

  lcd.setCursor(0, 1);
  // Example mapping: 10100 = Hello
  if (binaryValues[0] == 1 && binaryValues[1] == 0 &&
      binaryValues[2] == 1 && binaryValues[3] == 0 &&
      binaryValues[4] == 0) {
    lcd.print("Hello        ");
  } else if (binaryValues[0] == 1 && binaryValues[1] == 1 &&
             binaryValues[2] == 1 && binaryValues[3] == 0 &&
             binaryValues[4] == 0) {
    lcd.print("Yes          ");
  } else {
    lcd.print("Not Mapped   ");
  }

  delay(1000);
  lcd.clear();
}
