#include <LiquidCrystal.h>

enum Stan { IDLE, PROGRAMOWANIE, PRANIE, STOP_PRZEJDZ, KONIEC };
enum TypPrania { BAWALNIA, SYNTHETICS, DELICATES, EKO, CZYSZCZENIE };

LiquidCrystal lcd(12, 11, 5, 4, 3, 7);

Stan stan = IDLE;
TypPrania pranie = BAWALNIA;
unsigned long czasStartu = 0;
bool klik = false;
bool ostatniPrzycisk = HIGH;
unsigned long ostatniKlik = 0;

void setup() {
  pinMode(2, INPUT_PULLUP);
  pinMode(10, OUTPUT);
  digitalWrite(10, LOW);
  lcd.begin(16, 2);
  lcd.print("PRALKA AUTO");
  delay(2000);
}

void loop() {
  bool teraz = digitalRead(2);
  if (teraz != ostatniPrzycisk && millis() - ostatniKlik > 200) {
    ostatniKlik = millis();
    ostatniPrzycisk = teraz;
    if (teraz == LOW) klik = true;
  }

  int pot = analogRead(A0);
  if (pot < 100) pranie = BAWALNIA;
  else if (pot < 300) pranie = SYNTHETICS;
  else if (pot < 500) pranie = DELICATES;
  else if (pot < 700) pranie = EKO;
  else pranie = CZYSZCZENIE;

  switch (stan) {
    case IDLE:
      digitalWrite(10, LOW);
      lcd.setCursor(0, 0);
      lcd.print("Prog:");
      if (pranie == BAWALNIA) lcd.print("Bawalnia");
      else if (pranie == SYNTHETICS) lcd.print("Synth");
      else if (pranie == DELICATES) lcd.print("Delikat");
      else if (pranie == EKO) lcd.print("Eko");
      else lcd.print("Czyszczenie");
      lcd.setCursor(0, 1);
      lcd.print("Klik=START    ");
      if (klik) { klik = false; stan = PROGRAMOWANIE; lcd.clear(); }
      break;

    case PROGRAMOWANIE:
      digitalWrite(10, LOW);
      lcd.setCursor(0, 0);
      lcd.print("Wybrano:");
      if (pranie == BAWALNIA) lcd.print("Bawalnia");
      else if (pranie == SYNTHETICS) lcd.print("Synth");
      else if (pranie == DELICATES) lcd.print("Delikat");
      else if (pranie == EKO) lcd.print("Eko");
      else lcd.print("Czyszczenie");
      lcd.setCursor(0, 1);
      lcd.print("Klik=START    ");
      if (klik) { klik = false; stan = PRANIE; czasStartu = millis(); lcd.clear(); }
      break;

    case PRANIE:
      digitalWrite(10, HIGH);
      lcd.setCursor(0, 0);
      lcd.print("PRANIE...     ");
      lcd.setCursor(0, 1);
      lcd.print("Silnik ON     ");
      if (klik) { klik = false; stan = STOP_PRZEJDZ; czasStartu = millis(); lcd.clear(); }
      else if (millis() - czasStartu >= 10000) {
        stan = KONIEC;
        digitalWrite(10, LOW);
        lcd.clear();
      }
      break;

    case STOP_PRZEJDZ:
      digitalWrite(10, LOW);
      lcd.setCursor(0, 0);
      lcd.print("STOP          ");
      lcd.setCursor(0, 1);
      lcd.print("Klik=START    ");
      if (klik) { klik = false; stan = PRANIE; czasStartu = millis(); lcd.clear(); }
      else if (millis() - czasStartu >= 1000) { stan = IDLE; lcd.clear(); }
      break;

    case KONIEC:
      digitalWrite(10, LOW);
      lcd.setCursor(0, 0);
      lcd.print("KONIEC PRANIA!");
      lcd.setCursor(0, 1);
      lcd.print("Klik=reset    ");
      if (klik) { klik = false; stan = IDLE; lcd.clear(); }
      break;
  }
}
