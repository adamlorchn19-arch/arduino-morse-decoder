#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int buttonPin = 2;
const int buzzerPin = 9;
const int dashTime = 300;      // press shorter than this = dot, longer = dash (ms)
const int letterTime = 1500;   // silence after last press that ends a letter (ms)
String pattern = "";           // the dots and dashes collected so far
unsigned long lastRelease = 1; // when the button was last released
int column = 0;                // where the next letter is written

char decode(String p) {
  if (p == ".-")   return 'A';
  if (p == "-...") return 'B';
  if (p == "-.-.") return 'C';
  if (p == "-..")  return 'D';
  if (p == ".")    return 'E';
  if (p == "..-.") return 'F';
  if (p == "--.")  return 'G';
  if (p == "....") return 'H';
  if (p == "..")   return 'I';
  if (p == ".---") return 'J';
  if (p == "-.-")  return 'K';
  if (p == ".-..") return 'L';
  if (p == "--")   return 'M';
  if (p == "-.")   return 'N';
  if (p == "---")  return 'O';
  if (p == ".--.") return 'P';
  if (p == "--.-") return 'Q';
  if (p == ".-.")  return 'R';
  if (p == "...")  return 'S';
  if (p == "-")    return 'T';
  if (p == "..-")  return 'U';
  if (p == "...-") return 'V';
  if (p == ".--")  return 'W';
  if (p == "-..-") return 'X';
  if (p == "-.--") return 'Y';
  if (p == "--..") return 'Z';
  if (p == "---.") return ' ';

  return '?';                  // unknown pattern
}

void setup() {
  Serial.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.print("Press to type");
}

void loop() {
  // 1. Read one press and classify it as a dot or a dash
  if (digitalRead(buttonPin) == LOW) {
    delay(20);                                  // debounce
    if (digitalRead(buttonPin) == LOW) {        // still pressed: a real press
      unsigned long start = millis();

      tone(buzzerPin, 1000);                    // beep while pressed
      while (digitalRead(buttonPin) == LOW) { }
      noTone(buzzerPin);

      unsigned long duration = millis() - start;
      Serial.println(duration);
      delay(50);

      if (duration < dashTime) {
        pattern += ".";
      } else {
        pattern += "-";
      }

      lastRelease = millis();

      lcd.setCursor(0, 1);
      lcd.print("                ");
      lcd.setCursor(0, 1);
      lcd.print(pattern);
    }
  }

  // 2. Letter finished? (symbols collected and enough silence)
  if (pattern.length() > 0 && millis() - lastRelease > letterTime) {
    if (column == 0) {
      lcd.setCursor(0, 0);
      lcd.print("                ");   // clear the first row on the first letter
    }
    lcd.setCursor(column, 0);
    lcd.print(decode(pattern));
    column++;
    if (column > 15) column = 0;

    pattern = "";              // start a new letter
    lcd.setCursor(0, 1);
    lcd.print("                ");
  }
}
