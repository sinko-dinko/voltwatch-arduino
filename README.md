# VoltWatch | Arduino-Spannungsmonitor

![Simulierter Spannungsverlauf mit Alarm und Hysterese](VoltWatch_Simulation.png)

VoltWatch misst ein Potentiometersignal, glättet es mit einem gleitenden
Mittelwert und signalisiert Unterspannung mit der eingebauten LED. Es ist
ein Lernprojekt für Messtechnik und Embedded Systems, kein Schutzgerät.

## 1. Sofort testen: ohne Hardware

`simulator.html` lokal in Chrome, Edge oder Firefox öffnen. Kein Konto, keine
Installation und keine Internetverbindung erforderlich.

| Versuch | Erwartung |
| --- | --- |
| 3,00 V, dann „Kurzer Einbruch“ | Der Rohwert fällt für eine Messung; der Mittelwert bleibt über 2,00 V. Die LED bleibt aus. |
| Auf 1,70 V stellen | Nach einigen Messungen springt die LED an. Bei ausgeglichenen 3,00 V sind es im Modell vier Messungen. |
| Zurück auf 2,10 V | Die LED bleibt an. Das ist der Hysteresebereich zwischen den Schaltschwellen. |
| Weiter auf 2,60 V | Die LED geht aus, sobald der Mittelwert mindestens 2,20 V erreicht. |

„Testsequenz abspielen“ zeigt alle Zustände nacheinander. Exportiere die
Daten als CSV. Die Zeitwerte in der Simulation sind Modellzeit, keine
Messung der Genauigkeit deines Computers. `demo.csv` enthält den
reproduzierbaren Beispielverlauf aus dem C++-Test.

## 2. Auf dem Arduino aufbauen

Vorgesehen: **Arduino UNO R3**, USB-Kabel, 10-kΩ-Linearpotentiometer sowie
Breadboard und Steckkabel. Die Warn-LED ist auf dem Board.

1. USB abziehen, bevor du verkabelst.
2. Die beiden äußeren Anschlüsse des Potentiometers an **5V** und **GND**
   des UNO R3 anschließen. Den Schleifer (bei vielen Potentiometern der
   mittlere Anschluss; bei Unsicherheit das Datenblatt prüfen) an **A0**.
3. Per USB anschließen, `VoltWatch.ino` und `monitor.h` zusammen in einen Ordner `VoltWatch` kopieren. In der Arduino IDE `VoltWatch.ino`
   öffnen, **Arduino Uno** und den richtigen Port auswählen, hochladen und
   den Seriellen Monitor auf **115200 Baud** stellen.
4. Langsam herunterdrehen, warten, dann wieder hochdrehen. Vergleiche die
   Warn-LED mit den Feldern `mean_mv` und `alarm`. Beim Vergleich mit dem
   Simulator: Schwellen beziehen sich auf den Mittelwert, nicht den Rohwert.

**Nur das vom Arduino selbst versorgte Potentiometer anschließen.** A0
nicht an Akkupacks, Netzspannung, Steckdosen oder andere externe Quellen
anschließen. Die nominale 5-V-Referenz des Beispiels ist nicht kalibriert.
Andere Arduino-Modelle können andere ADC-Eingangsgrenzen oder eine andere
Auflösung haben. Anleitung: [Arduino UNO R3 Analog Input](https://docs.arduino.cc/tutorials/uno-rev3/AnalogInput).

## 3. So funktioniert es

- Das Programm liest A0 nominal alle 100 ms. Der ADC liefert beim UNO R3
  Werte von 0 bis 1023; die Software rechnet diese näherungsweise in
  Millivolt um.
- Ein Ringpuffer hält die letzten fünf Messungen. In der Startphase nutzt
  der Filter nur die bereits eingetroffenen Werte.
- Der Alarm schaltet bei einem gerundeten Mittelwert von höchstens 2000 mV
  ein und ab 2200 mV wieder aus. Dazwischen bleibt der vorherige Zustand
  erhalten. Glättung hilft gegen kurze Einbrüche, verzögert aber die Meldung
  eines echten Signalwechsels.
- CSV-Spalten: `time_ms,adc,raw_mv,mean_mv,alarm`; `alarm=1` bedeutet LED an.

## 4. Mach es zu deinem Projekt

**Erster Versuch:** Spiele die Testsequenz ab und exportiere die CSV-Datei.
Markiere, wann der Rohwert unter 2,00 V fällt und wann der Alarm angeht.
Rechne die Verzögerung aus den Zeitstempeln aus. Warum löst der einzelne
Einbruch bei 500 ms den Alarm nicht aus?

**Erste eigene Änderung:** Ändere im Sketch `WINDOW` von 5 auf 3. Teste
erneut und dokumentiere, was sich bei der Reaktionszeit und beim einzelnen
Einbruch ändert. Wichtig: Der Browser-Simulator ist ein separates Modell;
die Änderung im C++-Code ändert den Browser nicht automatisch. Um auch
die Simulation anzupassen, ändere die Fenstergröße in ihrem `model()`.
Die mitgelieferten Tests prüfen bewusst die ursprüngliche 5er-Konfiguration.

**Für dein Portfolio:** Ein Screenshot oder ein eigenes Foto der Schaltung,
deine exportierte Messkurve und zwei Sätze darüber, welchen Kompromiss
zwischen Glättung und Reaktionszeit du gemessen hast. Kennzeichne
simulierte Daten als Simulation. Poste erst nach deinem eigenen Versuch.

## Getestet

Der C++-Messkern wurde mit einem PC-Compiler getestet: ADC-Umrechnung,
Anlauf, Schwellen, kurzer Einbruch und Signalwechsel. Der Simulator
erzeugt bei der Demo dieselbe CSV-Reihe wie der C++-Messkern.
Die Arduino-Kompilierung und die echte Schaltung wurden hier nicht getestet.

Optional, im Projektordner mit g++ und Node.js:

```sh
g++ -std=c++11 -Wall -Wextra -Werror test_monitor.cpp -o test_monitor
./test_monitor
node check_browser_model.js
```
