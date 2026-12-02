# Fritzchen
Fritzchen ist ein Labyrinth-Spiel.

## Ziel
Mehr Punkte zu erlangen, als der Gegenspieler. D.h:
- Den anderen Spieler zu ticken, bzw. mit dem Ball zu treffen
- Nicht getickt werden, bzw. nicht vom Ball getroffen werden
- Im Ein-Spieler-Modus, Erna zu Überlisten ins Haus zurück zugehen.

## Tastatur Belegung

Zum Steuern von Erna bei zwei Spielern und Fritchen,
gilt folgende tastatur Belegung.

 Fritzchen       | Erna            | Function               |
 :---------------|:----------------|:-----------------------|
 Curser-Up       | W               | Oben                   |
 Curser-Down     | S               | Unten                  |
 Curser-Left     | A               | Links                  |
 Curser-Right    | D               | Rechts                 |
 R-Shift         | L-Shift         | Rennen                 |
 R-Ctr           | L-Ctr           | Ball werfen            |

## Erna Modi

Erna hat mehrere Modi. Bei zwei Spielern wechselt sich die Ticker Rolle
alle 30 Sekunden ab.

Bei einem Spieler übernimmt die Automatik Erna und Erna hat zwei weitere Modi.

 Modus                 | Farbe   | Notiz         | Erna 1 Spieler Verhalten      | Dauer |
 :---------------------|:--------|:--------------|:------------------------------| -----:|
 Fritzchen ticker      | Pink    | 1 + 2 Spieler | Entfernt sich von Fritzchen   | 30s   |
 Erna ticker           | Rot     | 1 + 2 Spieler | Jagd Fritzchen                | 30s   |
 Erna Zufalls-Bewegung | Schwarz | 1 Spieler     | Zufällige Richtungsänderung   | 15s   |
 Erna Zufalls-Ziel     | Schwarz | 1 Spieler     | Geht zu einem zufälligen Ziel | 10s   |

## Regeln

### Allgemein
Punkte können beide erlangen, wenn sie
- den anderen Spieler mit einem Ball treffen
- den anderen Spieler ticken, wenn Sie Ticker sind.

 Ereignis        | Punkte |
 :---------------|-------:|
 Ball trifft     |     10 |
 Abgetickt       |    400 |

### Ein-Spieler

Bei einem Spieler übernimmt die Automatik Erna.

Fritzchen kann zusätzliche Punkte
erlangen, indem er Erna in den Haus-Bereich treibt.

 Ereignis         | Punkte |
 :----------------|-------:|
 Erna ticker      |    100 |
 Zufall-Modus     |   1000 |
 Fritzchen ticker |  10000 |


Nur Erna ist es erlaubt den Haus-Bereich zu betreten.
