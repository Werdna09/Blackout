# BLACKOUT

Hratelný technický prototyp izometrického zombie survival roguelike v C++20.
Run začíná na křižovatce u kruhového náměstí. Hlavní ulice se větví mezi
obytnými bloky, parkem a dvory. Walker reaguje na hráče v dohledu a při ztrátě výhledu
pokračuje k jeho poslední známé poloze. Po smrti lze rovnou začít nový run.

![Herní snímek ručně vytvořené čtvrti](docs/screenshots/architectural-cartography.png)

## Časová progrese

Hráč začíná na úrovni 1. Po každých 60 sekundách aktivní simulace získá úroveň
a vybírá jedno ze tří různých náhodných vylepšení. Čas, nepřátelé, střelba
i přebíjení během výběru stojí. Po volbě run pokračuje. Počet zabití úroveň
neovlivňuje. Horní HUD ukazuje čas, úroveň a postup k další minutě.

| Vylepšení | Účinek jedné volby | Maximum za run |
| --- | --- | --- |
| Vitality | +15 k maximálnímu i aktuálnímu HP | 5× |
| First aid | Okamžitě obnoví až 30 chybějících HP | opakovaně |
| Conditioning | +8 % k rychlosti pohybu | 5× |
| Stopping power | +15 % k poškození pistole, nejvýše na dvojnásobek základu | 5× |
| Quick draw | O 8 % kratší interval mezi výstřely | 6× |
| Fast hands | O 10 % kratší přebití | 5× |
| Extended magazine | +2 k velikosti zásobníku i počtu nabitých nábojů | 4× |
| Marksman | +12 % k dostřelu pistole | 5× |
| Thick skin | O 10 procentních bodů vyšší snížení příchozího poškození | 5× |
| Adrenaline | O 0,15 s delší ochrana po zásahu | 5× |

Jakmile zbývají méně než tři různé možnosti, do losování vstoupí také
okamžité nabití pistole (*Field reload*) a aktivace ochrany před zásahem
(*Brace*). Restart po smrti vrátí čas, úroveň i statistiky na výchozí hodnoty.

![Výběr vylepšení po první přežité minutě](docs/screenshots/level-up.png)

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
| 1, 2, 3 nebo kliknutí na řádek | Vybrat vylepšení a pokračovat v runu |
| F3 | Zobrazit nebo skrýt diagnostiku (FPS, poloha, počet entit). Při startu je skrytá. |
| Enter | Nový run po smrti |
| Q | Ukončit z pauzy nebo po smrti. Lze také zavřít okno. |

AUTO vybírá nejbližšího viditelného Walkera v dostřelu. Oba režimy sdílejí
stejnou pistoli včetně vylepšeného dostřelu, poškození, kadence, přebíjení
a kapacity zásobníku. Výchozí zásobník má osm ran. Náhradní zásobníky jsou
v tomto prototypu neomezené.

## Technický základ

- Knihovna `blackout_core` simuluje svět v 2D po krocích 1/60 s. Jeden snímek
  dožene nejvýše osm kroků. Pauza, výběr vylepšení a výsledková obrazovka zastaví čas runu.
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
- CTest obsahuje deset scénářů bez okna a jeden volitelný grafický test.
  Testy progrese ověřují přesný okamžik postupu, pozastavení, restart, limity
  vylepšení a společné parametry střelby. Debug i Release prošly všemi
  jedenácti testy na Linuxu přes GLFW/X11 a OpenGL.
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
