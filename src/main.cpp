#include <Arduino.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Startzeit hier direkt eintragen (Stunden, Minuten, Sekunden)
int stunden = 12;
int minuten = 34;
int sekunden = 0;

// Startdatum hier eintragen
int tag = 12;
int monat = 8;
int jahr = 2026;

unsigned long letzterMillis = 0;

void setup() {
  lcd.begin(16, 2);
}

void loop() {
  // Prüfen, ob genau 1 Sekunde vergangen ist
  if (millis() - letzterMillis >= 1000) {
    letzterMillis = millis();
    sekunden++;

    // Zeitlogik weiterschalten
    if (sekunden >= 60) {
      sekunden = 0;
      minuten++;
    }
    if (minuten >= 60) {
      minuten = 0;
      stunden++;
    }
    if (stunden >= 24) {
      stunden = 0;
      // Tag-Wechsel könnte man hier bei Bedarf einbauen
    }

    // --- ANZEIGE AUF DEM LCD ---
    lcd.clear();
    
    // Erste Zeile: Datum
    lcd.setCursor(3, 0);
    if (tag < 10) lcd.print("0");
    lcd.print(tag);
    lcd.print(".");
    if (monat < 10) lcd.print("0");
    lcd.print(monat);
    lcd.print(".");
    lcd.print(jahr);

    // Zweite Zeile: Uhrzeit
    lcd.setCursor(4, 1);
    if (stunden < 10) lcd.print("0");
    lcd.print(stunden);
    lcd.print(":");
    if (minuten < 10) lcd.print("0");
    lcd.print(minuten);
    lcd.print(":");
    if (sekunden < 10) lcd.print("0");
    lcd.print(sekunden);
  }
}