# BLACKOUT

Hratelný technický prototyp izometrického zombie survival roguelike v C++20.
Run začíná na křižovatce u kruhového náměstí. Hlavní ulice se větví mezi
obytnými bloky, parkem a dvory. Walker reaguje na hráče v dohledu a při ztrátě výhledu
pokračuje k jeho poslední známé poloze. Po smrti lze rovnou začít nový run.

![Herní snímek ručně vytvořené čtvrti](docs/screenshots/architectural-cartography.png)

## Sestavení na Linuxu

Potřebujete kompilátor C++20, CMake 3.20 nebo vyšší, Ninja a vývojové soubory
raylib **6.2.0** včetně CMake konfigurace. Na testovaném CachyOS je poskytl
balíček `raylib` ve verzi `6.2-1.1`. CMake vyžaduje přesnou verzi a linkuje
exportovaný cíl `raylib`. S nainstalovanými závislostmi sestavení funguje
offline. Při vlastní instalaci lze předat prefix pomocí `-DCMAKE_PREFIX_PATH`.

Příkazy z kořene projektu pro Debug a Release:

```sh
cmake -S . -B build/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/Debug
ctest --test-dir build/Debug --output-on-failure

cmake -S . -B build/Release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/Release
ctest --test-dir build/Release --output-on-failure
```

Spuštění hry v grafické relaci:

```sh
./build/Release/blackout
```

Krátká grafická zkouška se sama ukončí po 120 snímcích:

```sh
./build/Release/blackout --smoke
```

V grafické relaci lze přidat test, který porovnává vykreslené pixely před domem
a za ním. Pro Release byly ověřeny tyto příkazy.

```sh
cmake -S . -B build/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DBLACKOUT_GRAPHICS_TESTS=ON
cmake --build build/Release
ctest --test-dir build/Release --output-on-failure
```

## Ovládání

| Vstup | Akce |
| --- | --- |
| WASD | Pohyb podle obrazovky |
| T | Okamžitě přepne AUTO / MANUAL |
| Myš, levé tlačítko | V MANUAL zamiřte na zem u nohou cíle a vystřelte. Tlačítko lze držet. |
| R | Přebít pistoli. Po poslední ráně začne přebití automaticky. |
| Esc | Pauza / pokračování |
| F3 | Zobrazit nebo skrýt diagnostiku (FPS, poloha, počet entit). Při startu je skrytá. |
| Enter | Nový run po smrti |
| Q | Ukončit z pauzy nebo po smrti. Lze také zavřít okno. |

AUTO vybírá nejbližšího viditelného Walkera v dostřelu. Oba režimy sdílejí
zásobník na osm ran, dobu mezi výstřely i přebíjení. Náhradní zásobníky jsou
v tomto prototypu neomezené.

## Technický základ

- Knihovna `blackout_core` simuluje svět v 2D po krocích 1/60 s. Jeden snímek
  dožene nejvýše osm kroků. Pauza a výsledková obrazovka zastaví čas runu.
- Pootočené obdélníkové půdorysy určují kolize, výhled i zásahy. Pro pohyb
  se zvětšují o poloměr postavy. Navigace předpočítá viditelné spojnice mezi
  odsazenými rohy budov a hledá objížďku Dijkstrovým algoritmem.
- Spawn cyklicky zkouší vstupy do čtvrti, kontroluje volné místo a odstup od
  hráče i ostatních Walkerů. Limit je 32 Walkerů. Jejich vzájemná separace
  během pronásledování zůstává pro další iteraci.
- Světová jednotka odpovídá jednomu metru. Ortografická kamera sleduje hráče
  pod úhlem přibližně 37° nad terénem. Výšky vstupují pouze do vykreslování.
  Domy mají parametrický půdorys, výšku a typ střechy. Překážky včetně aut,
  kmenů, laviček a zátarasů používají stejný půdorys při kolizi i navigaci.
- Hloubkový buffer rozhoduje o zákrytu budovou pro každý pixel. Schovaného
  hráče připomíná slabá silueta. Kamera, vykreslení i převod polohy myši
  používají společné měřítko.
- CTest obsahuje sedm scénářů bez okna a jeden volitelný grafický test.
  Debug i Release prošly všemi osmi na Linuxu přes GLFW/X11 a OpenGL.
  Windows čeká na ověření.

## Výtvarné podklady

Domy i městský mobiliář vznikají z původní geometrie. Postavy používají
vlastní **zástupný atlas** s osmi směry, fázemi kroku a samostatnou pózou
hráče při výstřelu. Walker má dvě varianty oblečení. Zdrojem atlasu je
`assets/characters/draw_atlas.py` (Python a Pillow pouze pro jeho obnovu).
Sestavení kopíruje hotový atlas a písmo vedle spustitelného souboru.
HUD používá Fira Sans SemiBold s přiloženou licencí [SIL OFL 1.1](assets/fonts/FiraSans-OFL.txt).

Schválený koncept a měřítko popisuje [ART_DIRECTION.md](docs/ART_DIRECTION.md).

Další etapy vývoje popisuje [WORKPLAN.md](WORKPLAN.md).
