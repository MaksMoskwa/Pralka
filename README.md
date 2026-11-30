# 🧺 Pralka Automatyczna — Arduino

Symulacja pralki automatycznej na Arduino UNO z użyciem **maszyny stanów** (state machine).

## 📦 Co jest w projekcie

- **Arduino UNO** — mikrokontroler
- **LCD 1602** (podłączenie bezpośrednie, bez I2C) — wyświetlacze aktualny program i stan pralki
- **Silnik DC** — symbolizuje bęben pralki (kręci się podczas prania)
- **Przycisk** — Start / Stop / Reset
- **Potencjometr** — wybór rodzaju prania

## 🧠 Maszyna Stanów

Projekt używa `enum Stan` do zarządzania przejściami między stanami:

| Stan | Opis |
|---|---|
| `IDLE` | Gotowość — wybór programu potencjometrem |
| `PROGRAMOWANIE` | Potwierdzenie wyboru |
| `PRANIE` | Silnik kręci się (10 sekund) |
| `STOP_PRZEJDZ` | Zatrzymanie — po 1s wraca do IDLE |
| `KONIEC` | Koniec cyklu — sygnał wizualny |

## 🔧 Podłączenie

| Arduino | Element |
|---|---|
| D2 | Przycisk (do GND, wewn. pull-up) |
| D10 | Silnik DC |
| A0 | Potencjometr |
| D12 | LCD RS |
| D11 | LCD EN |
| D5 | LCD D4 |
| D4 | LCD D5 |
| D3 | LCD D6 |
| D7 | LCD D7 |

## 🚀 Jak uruchomić

1. Zainstaluj **Arduino IDE** (https://www.arduino.cc/)
2. Otwórz plik `pralka.ino`
3. Podłącz sprzęt zgodnie z tabelą wyżej
4. Kliknij **Upload** (→)
5. Używaj potencjometru do wyboru programu, przycisku do sterowania

## 📋 Rodzaje prania (potencjometr)

| Zakres ADC | Program |
|---|---|
| 0–99 | Bawełna 95°C |
| 100–299 | Syntetyki 40°C |
| 300–499 | Delikatne 30°C |
| 500–699 | Eko 60°C |
| 700–1023 | Szybkie 20°C |

## 🛠️ Technologie

- C++ (Arduino)
- LiquidCrystal (biblioteka standardowa)
- Maszyna stanów (state machine)

## 📄 Licencja

MIT
