

**Projektbeschreibung und Anforderungen**

Ich möchte mit meinem Arduino Uno und dem angeschlossenen 128x160 LCD Display ein ganz altes Projet, damals noch mit ASCII-Grafik und geschrieben in Tubo-Pascal wieder neu aufleben lassen.

Das alte Projekt ist auf GitHub hinterlegt, siehe https://github.com/frefranz/xmas3
Dort ist auch ein Screenshot verfügbar, siehe https://github.com/frefranz/xmas3/blob/main/screenshot_xmas3.jpg

Das neue Projet soll möglichst ähnlich aussehen und natürlich statt in ASCII-Grafik mit Pixel-Grafik realisiert werden.

Das Projekt soll im Verzeichnis ..\gitlab_repos\arduino-uno_with_128x64_lcd-display entstehen, das unter src/main.cpp gespeicherte Programm zur einfachen Textdarstellung diente nur als Verdrahtungs-Check um zu sehen, ob das Display funktioniert, dieses Programm darf entsprechend des neuen Projekts abgeändert werden.

Es soll ein weihnachtiches Bild im Landscape-Format entstehen, 160 Pixel horizontal und 128 Pixel vertikal.

Der Bildhintergrund ist schwarz
Das Bild besteht aus einem Weihnachtsbaum rechts im Bild und einer zweizeiligen Schrift links im Bild
Eine braune Linie bildet den Boden nach
Weiße Schneeflocken sollen von oben "herabfallen" (Animation)
Informal_Requirements
Die Schrift:
Schriftinhalt: 1. Zeile "MERRY CHRISTMAS", 2. Zeile "AND A HAPPY NEW YEAR"
Die Schrift soll linksbündig den oberen linken Bildquadranten ausfüllen
Schriftfarbe: gelb
Alle Schrifteigenschaften (Zeilenposition, Größe, Farbe etc.) sind zu parametrisieren um ein späteres Feinetuning zu ermöglichen

Der Weihnachtsbaum:
Der Weihnachtsbaum soll grün mit einem braunen Stamm sein
Der Weihnachtsbaum soll symmetrisch ausgeführt werden
Links und rechts am Weihnachtsbaum soll jeweils eine rote Kerze abgebildet werden
Der Weihnachsbaum soll etwa 5-6 Zweige erhalten, mit einer Kerze am Ende eines jeden Zweigs
Ein gelber Bildpunkt auf jeder Kerze soll eine leuchtende Kerze darstellen, falls möglich
Der Stamm des Weihnachtsbaum soll ungefähr 15% der Gesamthöhe des Weihnachtsbaum betragen (100% = Stamm plus Baum)
Der gesamte Weihnachtsbaum soll so weit rechts positioniert werden, dass rechts vom Weihnachtsbaum noch etwa 20% der Bildbreite verbleiben.
Alle notwenigen Eigenschaften des Weihnachtsbaums sind zu parametrisieren um ein späteres Feinetuning zu ermöglichen

Der Boden:
Eine braune Linie bildet den Boden nach
Falls möglich, kann die Linie ganz leicht wellig gezeichnet werden (im Rahmen von 2-3 Pixel) um den Boden realistischer darzustellen

Die animierten Schneeflocken:
Die Schneeflocken soll es in 2 Ausführungen geben:
Ein Quadrat von 2x2 Bildpunkten
Ein X aus jeweils 3 Bildpunkten in der diagonalen Darstellung
Die Schneeflocken sollen zufallsmäßig erzeugt werden
Etwa 12 Schneeflocken entlang der Bildbreite
Die Schneflocken sollen langsam herabfallen, etwa 15 Sekunden falldauer von oben nach unten
Wenn die Schneeflocken auf ein Hindernis treffen, sollen sie ausgeblendet werden und danach wieder sichtbar werden.
Schneeflocken, die am Boden angekommen sind, werden dann gelöscht
Optional: wenn eine Schneeflocke am Boden oder auf einer bereits am Boden liegenden angekommen ist, bleibt sie liegen. Liegen mehr als 2 Schneeflocken übereinander, wird die unterste Schneeflocke gelöscht, so dass nie mehr als 2 Schneeflocken übereinander liegen.
Alle notwenigen Eigenschaften der Schneeflocken-Animation sind zu parametrisieren um ein späteres Feinetuning zu ermöglichen