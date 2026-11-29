# Weihnachtsbild auf dem Arduino Uno

Ein ST7735S-Display zeigt im Querformat einen Weihnachtsbaum, einen
zweizeiligen Gruß und fallende Schneeflocken.

## Anschlüsse

Wie beim Verdrahtungstest: SCK an D13, SDA/MOSI an D11, CS an D10,
DC/RS an D9 und RESET an D8. Die 5-V-Ausgänge des Uno benötigen bei
nicht 5-V-toleranten Display-Eingängen einen 3,3-V-Pegelwandler.
Versorgung und Hintergrundbeleuchtung entsprechend dem Displaymodul
anschließen. A0 wird als offen gelassener Analogeingang für den Startwert
des Zufallsgenerators verwendet.

## Bauen und hochladen

Das PlatformIO-Projekt für `uno` bauen und auf den Arduino hochladen.
Der Ordner `src/pipecleaner_srcfiles` bleibt dabei vom Build ausgeschlossen.

## Anpassen

Die Konstanten am Anfang von `src/main.cpp` steuern Farben, Schriftposition
und -größe, Baumgeometrie, Boden und Schnee. Der kompakte 4x7-Pixel-Font
unterstützt Großbuchstaben, Leerzeichen und `&`. Die zweite Zeile passt bei
`TEXT_SCALE = 1` in die linke Bildhälfte; bei größeren Werten können Text
und Baum überlappen.

Die Kerzenbreite, die Höhe des roten Kerzenkörpers und die Flammenhöhe
lassen sich über `CANDLE_WIDTH`, `CANDLE_HEIGHT` und `FLAME_HEIGHT` einstellen.

Etwa jede Sekunde starten zufällig ein bis vier 3x3-X-Flocken
gleichzeitig an zufälligen Positionen entlang des oberen Randes. Frühere
Gruppen fallen währenddessen weiter. Anzahl und Abstand der Starts lassen sich
über `MIN_SNOWFLAKES_PER_START`, `MAX_SNOWFLAKES_PER_START` und
`SNOW_START_INTERVAL_MS` anpassen. Der Fall bis zum Boden dauert ungefähr
15 Sekunden. Hinter Schrift, Baum und Kerzen werden Flocken verdeckt; am
Boden verschwinden sie. Schnee sammelt sich nicht an.
