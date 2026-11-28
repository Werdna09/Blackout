# BLACKOUT — Game Design & Workplan

**Verze dokumentu:** 0.1  
**Stav projektu:** hratelný technický prototyp Fáze 1 na Linuxu<br>
**Datum:** 28. listopadu 2026  
**Platforma:** PC (Linux primárně, Windows sekundárně)  
**Jazyk implementace:** C++  
**Pracovní název:** BLACKOUT

> Město je mrtvé. Jeho obyvatelé však nikoliv.

Tento dokument je společným zdrojem pravdy pro herní design i vývoj. Popisuje cílovou podobu hry, hranice jednotlivých verzí, technické rozhodnutí a úkoly. Parametry uvedené jako *výchozí* jsou určeny k testování, nikoli definitivně vyvážené hodnoty. Nezaškrtnutý úkol není implementován.

---

## 1. Vize

BLACKOUT je izometrický zombie survival action roguelike odehrávající se v procedurálně generovaném městě. Kombinuje přístupnost akčních her s automatickými útoky, postupné budování schopností během runu, městský průzkum a taktické rozhodování o pohybu, hluku a orientaci.

Město není jen dekorací. Ulice vedou hordy, budovy brání průchodu i výhledu, křižovatky vytvářejí nečekaná ohrožení a hluk mění chování nakažených.

Hra má dva rovnocenné režimy: **Normal**, vhodný pro dynamickou a přístupnou akci, a **Dark**, založený na omezeném výhledu, vlastní střelbě a orientaci podle zvuků.

### 1.1 Designové pilíře

1. **Čas je zkušenost.** Postup hráče se odvíjí od přežití, nikoli od počtu zabitých nepřátel.
2. **Město je hratelné.** Trasa, únikové cesty a místa s vybavením mají taktický význam.
3. **Hluk má následky.** Boj nejen eliminuje nepřátele, ale může přivolat další.
4. **Dva způsoby přežití.** Jeden společný herní systém umožňuje uvolněnější automatický boj i napínavý manuální boj v mlze války.
5. **Silná vizuální identita.** Černobílá mapa s izometrickými postavami a omezenou barevností, nikoli kopie realistické 3D hry.
6. **Plynulé tempo.** Bez povinného managementu jídla a pití. Rozhodování má být smysluplné, nikoli administrativní.

### 1.2 Dohodnutá rozhodnutí

| Oblast | Rozhodnutí |
| --- | --- |
| Žánr | Izometrický zombie survival action roguelike |
| Herní svět | Nekonečně procedurálně generované město |
| Vizuální styl | Černobílá kartografická mapa s plnohodnotnými sprity postav |
| Normal | WASD, automatické zaměřování a útoky; rychlé přepnutí na manuální režim klávesou T |
| Dark | WASD + myš, pouze manuální zaměřování, směrový výhled a Fog of War |
| Zvuk | Slyšitelnost se promítá do AI i vizuálních zvukových vln |
| Screamer | Nakažený, který hlasitým křikem přiláká další zombie |
| Interiéry | Vstup do vybraných budov, například obchodů, nemocnic a radnic |
| Level-up | Každých 60 sekund přežití (výchozí interval); při výběru se hra pozastaví |
| Survival | Svižná akce; hlad a žízeň se neimplementují |
| Implementace | C++; předběžně raylib a CMake |

### 1.3 Rozsah a prioritizace

- **P0:** nezbytné pro základní hratelný prototyp.
- **P1:** nezbytné pro reprezentativní verzi hry.
- **P2:** rozšiřující obsah; realizovat až po ověření hlavní smyčky.

Nekonečné město, Dark a vybrané interiéry jsou cílovou součástí hry, nikoli volitelnými nápady k odstranění. Pouze jejich implementace je rozložena do více etap.

---

## 2. Herní smyčka a pravidla runu

### 2.1 Začátek a průběh

Hráč si vybere režim a následně přeživšího. Objeví se s počátečním vybavením v relativně bezpečné části města. Každý run má svůj seed, samostatné statistiky i postup.

Během hry hráč:

1. Volí trasu a prozkoumává aktuální čtvrť.
2. Vyhýbá se zombie nebo s nimi bojuje.
3. Hledá munici, léčiva, zbraně a užitečné vybavení.
4. Každou přežitou minutu získá úroveň a jedno vylepšení.
5. Reaguje na rostoucí nebezpečí, formující se hordy a změny prostředí.

Cyklus pokračuje do smrti hráče, případně do úspěšného ukončení runu, pokud později přidáme evakuaci. Cílem je, aby hra byla přirozeně zábavná i bez závěrečné mise.

### 2.2 Čas

- Čas plyne pouze v aktivním herním světě.
- Run začíná na úrovni 1. Po 60 sekundách aktivního přežití získá hráč úroveň 2, po 120 sekundách úroveň 3.
- V menu, při pauze, při výběru vylepšení a na výsledkové obrazovce běh času stojí.
- Zpožděná vykreslovací snímka nesmí způsobit vynechání level-upu.
- Pouhé zabíjení nepřátel nepřidává zkušenosti.
- Zabíjení slouží k uvolnění prostoru, ochraně hráče a případnému získání materiálu nebo vybavení.
- Obtížnost roste podle celkové doby přežití, nezávisle na tom, do jak daleké čtvrti hráč utekl.

### 2.3 Konec runu

Smrt ukončí run a vynuluje jeho vybavení, statistiky a progres. Výsledková obrazovka zobrazí dobu přežití, úroveň, počet eliminovaných zombie, prozkoumanou vzdálenost nebo počet čtvrtí a seed.

**Návrh pro pozdější verzi:** po přibližně 20–25 minutách lze obdržet možnost evakuace. Hráč se může rozhodnout odejít nebo pokračovat v nekonečném přežití. Nejde o povinný časový limit.

Trvalý progres mezi runy by měl přednostně odemykat nové postavy, zbraně či typy vylepšení, nikoli bezmyšlenkovitě zvyšovat základní statistiky.

---

## 3. Herní režimy a ovládání

### 3.1 Normal — automatický režim

Výchozí, přístupný režim. Hráč ovládá především pohyb a rozhoduje se, kam se přesune. Zbraň automaticky vybírá platného nepřítele v dostřelu, s přímou palebnou linií, a střílí podle svého cooldownu a stavu munice.

- Celá zobrazená oblast kamery je čitelná.
- Automatické míření neumožňuje střelbu skrze pevné překážky.
- Hráč může kdykoliv klávesou **T** přepnout mezi Auto a Manual.
- Přepnutí nezastavuje hru, neresetuje přebíjení a nezpůsobí výstřel navíc.
- UI zřetelně ukazuje aktuální stav: AUTO / MANUAL.

### 3.2 Normal — manuální režim

- Pohyb: WASD.
- Směr postavy a palby: poloha myši převedená do souřadnic světa.
- Levé tlačítko myši: útok / střelba.
- Klávesa T: návrat do automatického režimu.

Manuální ovládání umožní zvolit konkrétní cíl, střílet směrem k odhadované poloze nepřítele, cílit na Screamery nebo si šetřit munici.

### 3.3 Dark — Fog of War

Samostatný herní režim vybraný před začátkem runu. Hráč má manuální zaměřování po celou dobu; T v tomto režimu nemění typ míření.

- Postava se orientuje podle myši, nezávisle na pohybu. Může couvat nebo ustupovat bokem, aniž by přestala sledovat nepřítele.
- Hráč vidí pouze prostor ve směrovém zorném poli, který není zakrytý zdí nebo jinou neprůhlednou překážkou.
- Mimo zorné pole je mapa tmavě šedá. Nevidí aktuální pozice zombie, předměty, pohyb ani nově vzniklé události.
- Dříve viděné statické prvky mohou zůstat vykreslené jako poslední známá podoba mapy, nikoli jako živý obraz. Dosud neprozkoumané oblasti zobrazíme nejtmavěji.
- Zvuky poskytují omezenou informaci o možném nebezpečí i mimo výhled.
- Kamera ani ukazatele poškození nesmí prozradit skrytého nepřítele přes překážku. Zombie mohou hráče překvapit, ale hra má poskytovat přiměřené zvukové a vizuální varování.

**Výchozí parametry prototypu (k ladění):** zorný kužel 110–120°, dohled cca 18–24 herních metrů; bez všesměrového odhalování živých entit. Osvětlení, výstroj a schopnosti mohou později upravit dohled.

Dark není pouze změnou barevného filtru. Mění množství informací, které hráč skutečně obdrží, a vyžaduje odlišný způsob boje.

### 3.4 Výchozí ovládání

| Klávesa / vstup | Normal | Dark |
| --- | --- | --- |
| W, A, S, D | Pohyb | Pohyb |
| Myš | Zamíření v Manual | Zamíření |
| LMB | Útok v Manual | Útok |
| T | Auto ↔ Manual | Bez přepnutí (Manual uzamčeno) |
| R | Přebití | Přebití |
| E | Interakce / vstup do budovy | Interakce / vstup do budovy |
| 1, 2, 3 | Volba aktivní zbraně | Volba aktivní zbraně |
| Q | Speciální vybavení | Speciální vybavení |
| Esc | Pauza | Pauza |
| 1, 2, 3 / myš | Výběr vylepšení při level-upu | Výběr vylepšení při level-upu |

Klávesy kromě dohodnutého WASD, myši a T jsou návrh. Později budou přemapovatelné. Vylepšení musí spolehlivě převzít vstup při pauze, aby je číslice omylem nevybírala z běhu.

---

## 4. Výtvarný směr

Schválenou podobu města, měřítko a HUD upřesňuje [výtvarné zadání](docs/ART_DIRECTION.md). [Snímek z hratelného prototypu](docs/screenshots/architectural-cartography.png).

### 4.1 Kartografická izometrie

Předlohou je zaslaný černobílý obrázek s organickou sítí ulic. Nejde o texturu, po které by se jen pohybovala tečka, ale o skutečné prostředí odvozené z této vizuální myšlenky.

- Světle šedé až bílé městské bloky a plochy.
- Výrazné tmavé hlavní komunikace a tenčí lokální ulice.
- Rozdílná šířka silnic, chodníků, dvorů a průchodů.
- Jednoduché tvary budov s izometrickou výškou, obrysy a stíny.
- Náměstí, parky, železnice, mosty a jiné orientační body.
- Geometrie má tvořit čitelnou síť podobnou urbanistickému plánu.

Pohled bude ortografický a nakloněný; přesný úhel zvolíme při prototypování. Kamera sleduje hráče v prostoru, nikoli celou mapu z obrovské výšky.

### 4.2 Postavy a objekty

Použijeme původní, jednotně stylizované izometrické sprity. Postavy budou dostatečně velké a čitelné (prototypově přibližně 32–48 px vysoké při výchozím přiblížení, skutečná velikost podle testu).

- Plnohodnotný lidský tvar a jasně rozpoznatelná silueta.
- Základní animace: idle, walk/run, attack, hit, death.
- Viditelný směr těla; postupně směrové animace z více úhlů.
- Zbraň a efekt výstřelu podle aktuální výbavy.
- Rozlišitelné třídy zombie podle siluety a pohybu, nejen podle barvy.
- Auta, kontejnery, trosky, barikády, pouliční lampy a dveře jako čitelné objekty.

Postavy mají kontrastní konturu nebo kontaktní stín, aby nezanikly ani na černé silnici. Prvotní technický prototyp může používat jednoduché zástupné tvary, ale reprezentativní hratelná verze musí mít animované postavy.

### 4.3 Barevná pravidla

| Barva (výchozí) | Účel |
| --- | --- |
| Lomená bílá / světlá šedá | Městské bloky |
| Grafitová / téměř černá | Silnice, obrysy |
| Střední šedá | Objekty a stíny |
| Tmavá červená | Krev, kritické nebezpečí |
| Tlumená žlutá | Užitečné vybavení a významné světlo |

V Dark tmavé oblasti reprezentují nedostatek vizuální informace. Význam signálu nesmí být závislý jen na barvě; použijeme i tvar, animaci či ikonografii.

Krev, nábojnice a zbytky boje mohou tvořit dočasnou vizuální stopu. Počet dekorací musí být omezený kvůli výkonu nekonečného světa.

---

## 5. Nekonečné město

### 5.1 Model světa

Svět se skládá z městských segmentů (chunků), které se načítají podle okolí hráče. Nejde o nekonečnou paměť, ale o průběžně generovaný a streamovaný svět bez pevného viditelného konce.

- Každý run má hlavní seed.
- Souřadnice chunku a seed určují jeho základní geometrii.
- Chunky se generují podle potřeby před hráčem, nikoliv při překročení hranice na poslední chvíli.
- Neaktivní segmenty se odpojují ze simulace.
- Opětovná návštěva musí obnovit stejnou geometrii; změny světa se pro aktivní run uchovávají jako prostorově indexované rozdíly (vybrané zásoby, zničené barikády, otevřené dveře).
- Pracovní sada plnohodnotně simulovaných entit je omezená; případný objem uložených změn budeme měřit a podle potřeby řešit diskovým ukládáním nebo kompaktní reprezentací.

### 5.2 Generování ulic

Město nebude pouze soustava pravoúhlých čtverců. Prototyp začne ověřenou sadou segmentů a postupně přejde k organičtější proceduralitě.

Navržený postup:

1. Určit typ čtvrti a hlavní směry komunikací.
2. Vygenerovat konzistentní napojení ulic na všech hranách sousedních chunků.
3. Mezi hlavní komunikace doplnit lokální ulice, dvory, uličky a slepé odbočky.
4. Vymezit stavební bloky a rozdělit je na průchozí plochy a pevné překážky.
5. Vložit orientační body, vstupy, loot a překážky.
6. Validovat průchodnost cest, přístup k významným budovám a návaznost na sousední segmenty.
7. Při neplatném výsledku použít deterministickou náhradní variantu.

Generátor nesmí záviset na pořadí, v jakém hráč navštíví sousední segmenty. Napojení se musí shodovat i na záporných souřadnicích.

### 5.3 Typy čtvrtí

| Čtvrť | Charakter |
| --- | --- |
| Historické centrum | Křivolaké ulice, průchody, kompaktní bloky |
| Sídliště | Širší cesty, otevřená prostranství, obytné domy |
| Obchodní čtvrť | Obchody, parkoviště, zásoby, alarmy |
| Průmyslová zóna | Sklady, velké objekty, omezené průchody |
| Předměstí | Rozvolněná zástavba, zahrady, delší únikové trasy |
| Železniční areál | Náspy, podchody a překážky |

První generovaná verze použije maximálně dvě rozdílné čtvrti. Další budou přibývat po ověření navigace.

### 5.4 Průchodnost a spravedlnost

Mapou se musí skutečně dát projít, nikoli jen vizuálně. Hlavní silniční síť musí mít smysluplná spojení. Slepé uličky jsou legitimní nebezpečí, ale generátor nesmí hráče uzavřít do neřešitelné oblasti při načtení.

Nepřátelé se nesmí objevit přímo na hráči, uvnitř zdí nebo v neprůchodném prostoru. Vznikají mimo bezprostřední zorné pole s platnou cestou k aktivní oblasti.

Útěk do nového chunku nezruší hrozbu. Zombie v blízkosti hráče a pronásledující skupiny přecházejí mezi chunky; vzdálené skupiny lze agregovat do levnější reprezentace. Samotná změna chunku nesmí resetovat obtížnost ani vytvářet nekonečný zdroj zásob.

---

## 6. Budovy a průzkum

Ne každá budova musí mít vlastní interiér. Vstup je možný u vybraných označených budov a musí mít smysl z hlediska rizika a odměny.

| Budova | Typické vybavení | Riziko |
| --- | --- | --- |
| Obchod | Munice, běžné zásoby, užitečné předměty | Alarm, úzké regály |
| Nemocnice | Léčiva, obvazy, vzácné zdravotnické vybavení | Vysoká koncentrace zombie |
| Radnice | Mapové informace, přístupové klíče, orientační bod | Chodby, místnosti, omezené úniky |
| Policejní stanice | Zbraně, munice, ochranné vybavení | Ozbrojené varianty výstroje na zombie, větší hordy |
| Sklad | Materiál a technické vybavení | Rozlehlé temné prostory |

Vstup hráče probíhá interakcí s dveřmi. Základní interiér může být samostatná lokální scéna: menší procedurálně složený půdorys, dveře a průchody. Uvnitř platí stejné bojové a časové mechanismy; změna scény nezastaví čas přežití, pokud nejde o technickou pauzu načítání.

V první verzi s interiéry budou obchod, nemocnice a radnice. Až poté zvážíme komplexnější budovy. Zombie mají mít možnost vstoupit otevřeným průchodem; hráč nesmí opakovanými přechody mezi scénami automaticky resetovat boj. Zprvu postačí základní model stavu dveří a pronásledování u vstupu.

Žádné abstraktní sbírání jídla nebo vody pro samostatné ukazatele hladu či žízně.

---

## 7. Bojový systém

### 7.1 Základ

- Pohyb a směr zbraně jsou nezávislé.
- Každý útok respektuje cooldown, dostřel a překážky.
- Normal Auto a Manual používají stejnou simulaci zbraní; liší se pouze zdrojem zamíření a povelu k útoku.
- Střelné zbraně mají zásobník a přebíjení.
- Prototyp otestuje omezenou zásobu munice v kombinaci se zbraní na blízko. Pokud automatický boj příliš často promrhává munici, upraví se pravidla priorit a hospodaření, nikoli identita režimu.
- Boj zblízka používá oblast útoku, cooldown a případně odhození.
- Hráčova postava má HP, krátkou dobu ochrany po zranění a omezené možnosti léčení.

### 7.2 Výzbroj

| Zbraň | Role | Hluk |
| --- | --- | --- |
| Pálka / páčidlo | Opakovatelný boj zblízka | Nízký |
| Pistole | Univerzální, jednotlivé výstřely | Střední |
| Revolver | Silnější jednotlivé zásahy | Vyšší |
| Brokovnice | Kontrola skupin na krátkou vzdálenost | Vysoký |
| Samopal | Rychlá palba, spotřeba munice | Vysoký |
| Lovecká puška | Dálková přesná střelba | Vysoký |
| Mačeta / sekera | Úspora munice, riskantní blízký boj | Nízký |

Výchozí sloty: primární, sekundární, zbraň na blízko a dva sloty na speciální vybavení. Aktivní zbraň se vybírá podle upraveného ovládání. V první verzi stačí jedna aktivní střelná zbraň, jedna zbraň na blízko a následně brokovnice.

Mezi pozdější speciální vybavení patří světlice, zvukové návnady, přenosné barikády a výbušné či zápalné prostředky jako abstraktní herní předměty.

### 7.3 Poškození

Náklady a výhody budou čitelné: zdraví, poškození, doba útoku, rozptyl, dostřel, kapacita zásobníku, doba přebití, hlučnost, případně průraznost. Hodnoty se nastavují datově, nikoliv množstvím nesouvisejících konstant v kódu.

---

## 8. Zvuk, zvukové vlny a hordy

### 8.1 Zvuk jako systém

Zvuk v herním světě reprezentuje událost vznikající na konkrétní pozici v konkrétním okamžiku. Jedna událost má:

- původce a typ (výstřel, křik, alarm, kroky, návnada),
- pozici vzniku,
- intenzitu a základní dosah,
- čas vzniku a trvání,
- případně opakování.

Tento objekt sdílejí AI, zvukový výstup a vizualizace. Každá z těchto součástí má odlišnou roli: systém AI počítá vnímaný hluk, audio ozvučuje událost a UI kreslí informaci dostupnou hráči.

První verze může používat vzdálenost a konfigurovatelný dosah. Útlum přes zdi, různé typy prostředí a odlišná citlivost zombie přijdou postupně.

### 8.2 Vizuální zvuková vlna

Hluk vykreslíme ve světě pomocí krátce žijících rozpínajících se vln. Při izometrické projekci se kružnice přirozeně zobrazí jako elipsa na rovině ulice.

- Tichý zvuk vytvoří malou, nevýraznou vlnu.
- Střelba vytvoří rychlou výraznou vlnu s čitelným dosahem.
- Křik Screamers vytvoří výraznou sérii pulzů.
- Alarm může generovat opakované pulzy.
- Vlny postupně mizí; nevytvářejí trvalé překrytí mapy.
- V prototypu odpovídá maximální poloměr vlny základnímu dosahu zvuku. Později může útlum deformovat nebo omezovat zobrazený dosah.

**Normal:** hráč vidí vlny vznikající u dostupných zdrojů a získává představu o tom, kolik nepřátel mohl zvuk přilákat.

**Dark:** slyšitelný zvuk mimo zorné pole nesmí automaticky odhalit celý zdroj ani živé entity. Použijeme např. viditelný segment vlny nebo přibližný směrový signál. Přesná poloha zdroje mimo dohled nebude známa, pokud ji hráč skutečně nemá možnost určit. Vlastní hluk hráče je naopak možné zobrazit přehledně.

Vizualizace hluku má být volitelně nastavitelná z hlediska intenzity, tloušťky a přístupnosti; užitečná také pro hráče, kteří nehrají se zvukem.

### 8.3 Reakce nakažených

Nakažený může slyšet událost, vyhodnotit její intenzitu a vydat se k poslední známé poloze zdroje. Pokud na místě nic nenajde, hledá, postupně ztrácí zájem nebo se připojí k další skupině.

Zombie neznají automaticky aktuální polohu hráče, pokud jej nevidí ani neslyší. Je nutné omezit hromadné přepočítávání tras a opakované reakce na stejné události.

### 8.4 Screamer

Jedna z klíčových tříd nakažených, nikoli jen odolnější Walker.

- Po rozpoznání hráče nebo výrazného narušení svého okolí začne s krátkou čitelnou přípravou ke křiku.
- Pokud není včas zastaven, emituje silný zvuk, který přitáhne blízké zombie, může informovat režiséra hord o vznikající hrozbě a vyvolá rozpoznatelné zvukové vlny.
- Křik má omezenou frekvenci a chování má jasnou telegraph animaci.
- Předběžně nezpůsobuje přímé poškození; jeho nebezpečím je zorganizování hordy.
- Přerušení útoku nebo následující cooldown zabrání nekonečnému řetězení křiků.
- Křik neodhaluje nepřátele ve Fog of War, ale hráč jej může lokalizovat přibližně podle dostupného zvuku.

Křik má primárně přitahovat skutečné okolní zombie; případný dodatečný spawn bude omezen rozpočtem režiséra a pravidly spravedlivého spawnu.

---

## 9. Nepřátelé

Každá třída se liší svou taktickou funkcí a vizuální siluetou.

| Třída | Role | Fáze |
| --- | --- | --- |
| Walker | Pomalý základní nepřítel; tlak ve skupině | v0.1 |
| Runner | Rychlý pronásledovatel; brání bezstarostnému útěku | v0.1 |
| Screamer | Přivolává okolní zombie silným křikem | v0.2 |
| Brute | Odolný nepřítel, kontroluje prostor; později ničí barikády | v0.5 |
| Crawler | Nízký profil a odlišný pohyb | v0.5 |
| Armored | Nakažený s ochrannou výstrojí, jiná odolnost proti zásahům | v0.5 |
| Stalker | Přepady z krytu a okrajů výhledu | Později |
| Carrier | Po smrti dočasně kontaminuje prostor | Později |
| Hound | Rychlý nakažený živočich | Později |

### 9.1 Základní stavy AI

```
Idle / Wander
       ↓
InvestigateNoise → Search → Wander
       ↓             ↑
      Chase ─────────┘
       ↓
     Attack
       ↓
 Dead / Removed
```

Třídy mohou přidat specifické stavy, například Screamer Windup → Scream → Cooldown. Přechody určují smysly, vzdálenost, čas a stav cíle.

### 9.2 Navigace

- Světové souřadnice a navigační topologie jsou nezávislé na vykreslovací projekci.
- Pro prototyp lokální mřížka průchodnosti a jednoduchá detekce kolizí.
- Později hierarchická navigace: sousední městské bloky / ulice jako hrubý graf, detailní průchodnost v okolí entity.
- Pro početné hordy sdílené směry pohybu nebo lokální pole směru tam, kde to pomáhá; nepřepočítávat úplné hledání cesty každé zombie v každém snímku.
- Separace entit a regulace hustoty zamezí extrémnímu překryvu.
- Detailní AI běží v aktivním okolí; vzdálené hordy lze simulovat levněji.

---

## 10. Progrese a obtížnost

### 10.1 Level-up

Po každé přežité minutě se hra okamžitě pozastaví a nabídne tři různé kandidáty. Hráč vybere jedno vylepšení.

Pozastavení znamená, že neprobíhá pohyb, střelba, AI, poškození, přebíjení, cooldowny ani herní čas. UI zůstává aktivní; hudba může pokračovat odděleně od simulace.

V prototypu se losuje bez opakování z deseti základních vylepšení. Po dosažení limitu trvalé vylepšení z nabídky vypadne. První pomoc zůstává dostupná. Jakmile zbývají méně než tři možnosti, do losování se přidá okamžité přebití a jednorázová aktivace ochrany před zásahem. Pozdější rozšíření počítá s raritou a podmínkami podle dosažené úrovně.

### 10.2 Příklady vylepšení

| Název | Výchozí účinek (k ladění) |
| --- | --- |
| Kondice | +8 % rychlosti pohybu |
| Odolnost | +15 maximálního HP |
| Rychlé ruce | −10 % doby přebíjení |
| Přesná ruka | −15 % rozptylu |
| Silný úder | +15 % poškození zblízka |
| Tichý krok | −20 % hlučnosti pohybu |
| Adrenalin | Zvýšení rychlosti při nízkém HP |
| Specialista | Bonus pro konkrétní typ zbraně |
| Dobrý sluch | Čitelnější směrová indikace zvuku v Dark |
| Druhý dech | Lepší okamžitá hodnota léčiv |

Parametry se ukládají v jednotném datovém formátu. Aditivní a multiplikativní modifikátory mají zdokumentované pořadí; hodnoty, jako je rychlost nebo interval útoků, musí mít rozumné meze.

### 10.3 Hratelné postavy (P2)

- Policista — přesnost a střelné zbraně.
- Záchranář — léčiva a odolnost.
- Mechanik — technické vybavení a pasti.
- Kurýr — rychlost a mobilita.
- Hasič — odolnost a boj zblízka.
- Civilista — neutrální počáteční postava.

První prototyp používá jediného civilistu. Další postavy přibývají až po vyvážení základní hry.

### 10.4 Režisér obtížnosti

Centrální SpawnDirector řídí celkový rozpočet aktivních nepřátel, hustotu okolí hráče a časování hrozeb.

| Přežitý čas | Orientační vývoj obtížnosti |
| --- | --- |
| 0–5 min | Walkers, první Runner, základní průzkum |
| 5–10 min | Rostoucí počet zombie, Screamers a vznikající hordy |
| 10–15 min | Více kombinací tříd, nebezpečné průchody |
| 15–20 min | Velké skupiny a těžší nakažení |
| 20+ min | Vysoký tlak; potenciální evakuace nebo nekonečné pokračování |

Hodnoty nejsou definitivní. Hra musí nabídnout reálnou možnost přežít díky pohybu a chytrým volbám, nikoli každého hráče zabít po pevně stanoveném čase. Nekonečný růst obtížnosti musí mít výkonnostní meze; později lze zvyšovat kombinace a chování namísto nekonečného navyšování počtu entit.

---

## 11. UI, audio a přístupnost

### 11.1 Herní HUD

- Čas přežití, aktuální level a postup do dalšího level-upu.
- HP, aktivní zbraň, munice a stav přebíjení.
- Aktuální režim míření.
- Sloty speciálního vybavení a jejich cooldown.
- Výrazný, krátký signál blížícího se level-upu.
- V Dark pouze informace, které by hráč měl znát; minimapa neodhaluje živé skryté entity.
- Zatím žádné ukazatele hladu, žízně ani survival inventáře s komplikovanou správou.

### 11.2 Audio

- Rozlišitelné zvuky zbraní, zombie, křiku, kroků a prostředí.
- Směrové a vzdálenostně závislé přehrávání.
- Ominózní městský ambient místo neustále hlasité hudby.
- Posuvníky hlasitosti pro hudbu, efekty a prostředí.
- Souhra sluchu se zvukovými vlnami, bez nutnosti mít sluchátka.

### 11.3 Obrazovky

Hlavní menu → výběr režimu → volba postavy → run → pauza / level-up → výsledky → restart nebo menu.

---

## 12. Technická architektura

### 12.1 Výchozí stack

| Součást | Volba / návrh |
| --- | --- |
| Jazyk | C++20 |
| Grafika a platforma | raylib (ověřit společně při prvním buildu) |
| Build | CMake + volitelně Ninja |
| Kompilátor | GCC nebo Clang na Linuxu; podporu Windows ověřit později |
| Správa verzí | Git |
| Herní data | JSON, až bude potřebná datová vrstva; konkrétní knihovnu vybereme při implementaci |
| Testy | CTest a nezávislé testy herní logiky |
| Debug | Logování seedu, debug overlay, zobrazení kolizí a navigace |
| Formátování | Jednotný styl, později clang-format dle dohody |

Raylib je počáteční volba pro vlastní 2D izometrické vykreslování, ne závazek proti pozdějším technickým změnám. Přesné verze závislostí uzamkneme až po ověření funkčního buildu na vývojovém stroji. Nezačínáme tvorbou vlastního renderovacího enginu.

### 12.2 Souřadnice, simulace a vykreslování

Herní svět používá 2D souřadnice (x, y). Výška z slouží primárně k vykreslování budov a spritů, vrstvy interiéru lze reprezentovat oddělenými scénami.

Příklad izometrické projekce:

```text
screenX = (worldX - worldY) * scaleX
screenY = (worldX + worldY) * scaleY - heightZ
```

Transformace kamery se aplikuje následně. Inverzní projekci pro rovinu z = 0 použijeme k převodu polohy myši do světa. Budovy a postavy se třídí podle smysluplného hloubkového klíče. Kolize ani AI nesmí používat polohu ve vykreslovaném obraze.

Pohyb musí odpovídat očekávanému směru na obrazovce; diagonální pohyb normalizujeme. Simulace používá pevný časový krok (výchozí návrh 60 Hz), vykreslování oddělené. Omezený počet kroků při nestabilním snímkování ochrání před spirálou dohánění. Herní čas je odvozen od času skutečně simulovaného runu.

### 12.3 Modulární členění

```text
BLACKOUT/
├── assets/
│   ├── characters/
│   ├── zombies/
│   ├── environment/
│   ├── weapons/
│   ├── textures/
│   └── audio/
├── data/
├── src/
│   ├── main.cpp
│   ├── core/
│   ├── rendering/
│   ├── world/
│   ├── entities/
│   ├── combat/
│   ├── ai/
│   ├── audio/
│   ├── progression/
│   └── ui/
├── tests/
├── docs/
├── CMakeLists.txt
├── README.md
├── WORKPLAN.md
└── .gitignore
```

| Oblast | Odpovědnost |
| --- | --- |
| core | Game, stavová mašina, herní a simulační čas, vstup, run seed |
| rendering | Kamera, projekce, sprity, pořadí kreslení, efekty a maska viditelnosti |
| world | ChunkManager, generátor města, vrstvy scén, kolize, průchody a vstupy |
| entities | Player, Zombie, loot a ostatní entity; stav a životní cyklus |
| combat | Zbraně, zaměřování, útoky, munice, poškození |
| ai | Smysly, navigace, logika zombie, SpawnDirector |
| audio | SoundEvent, přehrání a distribuce akustických podnětů |
| progression | RunStats, UpgradeSystem, výpočet a modifikátory statistik |
| ui | Menu, HUD, level-up, výsledky, nastavení |

Nezavádíme složitý obecný ECS engine předem. Začneme přehlednými systémy a měřením. Větší změny datových struktur se provedou, pokud to vyžaduje množství entit a profilování.

### 12.4 Herní stavy a režimy

```text
GameState: MainMenu / Playing / Paused / LevelUp / GameOver
GameMode:  Normal / Dark
AimMode:   Auto / Manual
Scene:     Exterior / Interior
```

GameMode zůstává po dobu runu stejný. V Dark je AimMode vždy Manual. Scene nemění GameMode ani čas runu. GameState určuje, zda může běžet simulace.

### 12.5 Prostorové dotazy a viditelnost

Jedna společná reprezentace průchodnosti budov a překážek slouží pro kolize, navigaci a raycast. Pro výkon doplníme prostorový hash nebo lokální mřížku entit. Projekce mapy a maska Dark jsou oddělené od těchto dat.

Dark maska zohlední směrové zorné pole, dosah a neprůhledné překážky. Dynamické entity a loot jsou filtrovány podle skutečné viditelnosti před vykreslením; nestačí překrýt celý hotový obraz poloprůhlednou tmavou vrstvou.

### 12.6 Datová vrstva

Plánované soubory:

```text
data/
├── weapons.json
├── zombies.json
├── upgrades.json
├── characters.json
├── districts.json
└── settings.json
```

Zatím stačí malé výchozí struktury přímo v kódu. Při přechodu na JSON musí loader ověřovat známé identifikátory, povinné hodnoty, rozumné rozsahy a duplicity. Neplatná data mají jasnou diagnostiku. Uživatelova nastavení a případné uložené runy budou mimo soubory distribuovaných výchozích dat.

### 12.7 Výkon a kvalita

Výchozí testovací cíl: plynulých 60 FPS na vývojovém PC při rozumném rozlišení a alespoň 200 aktivních běžných zombie v testovací čtvrti; jde o cíl k ověření, nikoli garantovaný minimální hardware. Po měření upravíme počet entit, navigaci a streaming.

- Nepoužívat zbytečné alokace každou snímku.
- Reuse/despawn entit a omezená životnost efektů.
- Rozlišovat viditelnost, vzdálenost a aktivitu při simulačním rozpočtu.
- Předgenerovat potřebné sousední chunky bez viditelného dlouhého záseku.
- Měřit FPS, čas AI, čas generování a počet aktivních entit.
- Používat testovatelné funkce bez závislosti na grafice, kde je to možné.
- Auditovat, aby všechny distribuované assety byly vlastní nebo s vhodnou licencí; ukládat původ a licenci v docs.

---

# WORKPLAN

## 13. Roadmap

Etapy jsou řazené podle závislostí. Verze se uzavírá až po ověření definice hotového stavu; kalendářní termíny ani odhad celkové doby zde zatím nestanovujeme.

### Fáze 0 — Založení projektu (v0.0.1)

**Cíl:** reprodukovatelný build na Linuxu a prázdné funkční okno.

- [x] Založit Git repozitář a základní strukturu projektu.
- [x] Vložit tento WORKPLAN.md a stručný README.md.
- [x] Vytvořit CMakeLists.txt, zvolit a ověřit způsob připojení raylib.
- [x] Vytvořit minimální aplikaci src/main.cpp.
- [x] Ověřit Debug a Release build; zapnout základní warnings.
- [x] Ověřit spuštění, čisté ukončení okna a základní měření FPS.
- [x] Přidat první automatický test do CTest.
- [ ] Commitnout základ projektu.

**Hotovo, když:** čistý checkout lze sestavit podle README bez ručních zásahů do zdrojového kódu.

### Fáze 1 — Základní hratelnost (v0.1)

**Cíl:** první skutečně hratelný run v malé ručně vytvořené městské čtvrti.

- [x] Pevný simulační krok a stavy Playing / Paused / LevelUp / GameOver.
- [x] Světové souřadnice, projekce a inverzní transformace myši.
- [x] Izometrická kamera, WASD, normalizovaný diagonální pohyb.
- [x] Kartografická mapa, ulice, budovy a kolize.
- [x] Civilista s HP a zástupnými nebo prvními originálními sprity.
- [ ] Walkers a Runners, jednoduchá AI a základní navigace kolem bloků.
- [ ] Pistole, zbraň na blízko; brokovnice podle stability základu.
- [x] Automatické míření; manuální zamíření a střelba; T přepíná režim.
- [x] Damage, cooldown, munice, základní přebití a smrt.
- [x] Čas přežití a level-up za každých 60 sekund aktivní hry.
- [x] Náhodná nabídka tří vylepšení, nejméně deset variant.
- [ ] HUD, postupný růst obtížnosti, výsledky a restart.
- [x] Základní debug overlay.

**Hotovo, když:** hráč dokáže 5–10 minut přežívat, opakovaně levelovat, okamžitě měnit typ míření a zemřít bez zamrznutí hry; každá smrt umožní nový run bez restartu procesu.

### Fáze 2 — Zvuk a Dark (v0.2)

**Cíl:** skutečná odlišnost hry, dva funkční režimy.

- [ ] SoundEvent a citlivost zombie; vyšetřování poslední známé pozice zvuku.
- [ ] Vizualizace vln a rozlišení tichých a hlasitých zdrojů.
- [ ] Základní audio efekt zbraní, kroků a zombie.
- [ ] Screamer: telegraph, scream, cooldown a reakce okolních zombie.
- [ ] Výběr Normal / Dark před runem.
- [ ] Směrový kužel, dosah a zakrytí zdmi.
- [ ] Skrytí živých entit i informací mimo aktuální viditelnost.
- [ ] Základní paměť statické mapy a směrové zvukové signály.
- [ ] Ověřit zákaz auto-aim v Dark včetně stisku T a přechodu scén.
- [ ] Ladění UX v obou režimech.

**Hotovo, když:** Screamer reálně přesměrovává okolní zombie; v Dark hráč dokáže orientačně reagovat na zvuk mimo dohled, ale nevidí skryté zombie ani aktuální loot. Normal zůstává plně hratelný.

### Fáze 3 — Nekonečné město (v0.3)

**Cíl:** souvislý svět generovaný za pohybu.

- [ ] Identita chunku, globální seed a deterministické generování.
- [ ] Pravidla konzistentních spojů na hranicích.
- [ ] Nejméně dvě městské struktury s odlišnými trasami.
- [ ] Budovy, průchody a rozmístění základních zásob.
- [ ] Validace průchodnosti a deterministický fallback.
- [ ] Načítání předem, odpojování segmentů a omezený aktivní prostor.
- [ ] Navigace mezi chunky; zachování blízkých pronásledujících zombie.
- [ ] Ukládání změn chunků a zabránění resetu vybraného lootu.
- [ ] SpawnDirector nezávislý na poloze hráče.
- [ ] Profilování a stresový test delšího cestování.

**Hotovo, když:** hráč může libovolně pokračovat do sousedních čtvrtí bez slepých hranic světa, orientovat se podle ulic a při návratu nalézt stejnou geometrii; počet aktivních entit i načtených chunků zůstává omezený.

### Fáze 4 — Budovy a loot (v0.4)

**Cíl:** průzkum s jasnou cenou a odměnou.

- [ ] Interakční systém (E), dveře a stav vstupu.
- [ ] Samostatné průchozí interiéry obchodu, nemocnice a radnice.
- [ ] Spawn a distribuce zásob podle typu budovy.
- [ ] Perzistence loot stavu při návratu.
- [ ] Boj, zvuk a Fog of War v interiéru.
- [ ] Pronásledování přes vstup a bezpečný návrat do ulice.
- [ ] Jednoduchý inventář / sloty vybavení.
- [ ] Ověřit, že vstup do budovy není bezplatný reset boje.

**Hotovo, když:** typ budovy skutečně mění rozhodnutí hráče; vstup, průzkum a výstup fungují v obou herních režimech.

### Fáze 5 — Obsah a balanc (v0.5)

- [ ] Přidat Brute, Crawler a Armored.
- [ ] Rozšířit a odlišit výběr zbraní.
- [ ] Dodat speciální vybavení a návnady.
- [ ] Datové definice zbraní, zombie a vylepšení.
- [ ] Rozšířit pool vylepšení, rarity, maximální stacky a synergie.
- [ ] Počáteční alternativní postavy.
- [ ] Balanc munice, léčení, hluku, růstu obtížnosti a auto/manual.
- [ ] Ověřit, že rozmanité strategie (útěk, tichý boj, hlučný build) mají smysl.

**Hotovo, když:** více runů přirozeně vytváří rozdílné buildy a zajímavá rozhodnutí bez jedné zjevně dominantní strategie.

### Fáze 6 — Vizuální vertikální řez / alpha (v0.6)

- [ ] Originální animovaná postava a rozlišitelné animované zombie.
- [ ] Sjednotit izometrické objekty, hrany a stíny.
- [ ] Vylepšit efekty zásahů, zvuku, krve a palby.
- [ ] Kompletní HUD, menu, výsledková obrazovka, přemapování vstupu.
- [ ] Vyladit Dark masku v různých čtvrtích a interiérech.
- [ ] Dokončit zvukový mix a přístupnost.
- [ ] Otestovat dlouhé runy, výkonnost a stabilitu.
- [ ] Uzavřít evidenci původu a licencí použitých assetů.

**Hotovo, když:** lze předvést hratelnou a konzistentně vypadající verzi s oběma režimy, pokračujícím městem, vstupními budovami a výraznou vlastní identitou.

### Fáze 7 — Rozšíření a distribuce (v0.7+)

- [ ] Další čtvrti, typy budov a unikátní události.
- [ ] Rozhodnout o volitelné evakuaci, dalším nekonečném přežití a metaprogresi.
- [ ] Případné další typy zombie.
- [ ] Ukládání nastavení, statistik a případně přerušení runu.
- [ ] Linux distribuční build a ověření Windows.
- [ ] Externí playtesty, zpětná vazba, priority oprav.
- [ ] Stabilní veřejná verze až po odstranění kritických problémů.

---

## 14. Ověřovací scénáře

| ID | Scénář | Očekávaný výsledek |
| --- | --- | --- |
| T01 | Držet diagonální WASD po stejnou dobu jako jediný směr | Stejná velikost rychlosti pohybu |
| T02 | Zamířit myší na známý bod pod různými polohami kamery | Směr útoku odpovídá bodu ve světě |
| T03 | Vstoupit do pevné budovy z ulice | Kolize zabrání průchodu zdí |
| T04 | Stisknout T v Normal během cooldownu | Okamžitá změna režimu bez extra výstřelu a resetu cooldownu |
| T05 | Stisknout T a pokračovat v Dark | Manual zůstane aktivní |
| T06 | Počkat na level-up a nechat nabídku otevřenou | Čas, AI a poškození stojí; pokračují až po výběru |
| T07 | Zabít více zombie během minuty | Level-up stále nastane až podle přežitého času |
| T08 | Umístit zombie za neprůhlednou zeď v Dark | Není vidět; může být slyšena podle zvukových pravidel |
| T09 | Zombie projde z viditelné oblasti mimo kužel | Její živá poloha není dále zobrazována |
| T10 | Screamer dokončí křik | Okolní zombie v dosahu reagují; vzdálené mimo dosah nereagují bez dalšího důvodu |
| T11 | Zrušit přípravu křiku eliminací Screamera | Nevznikne dokončená zvuková událost |
| T12 | Načíst shodné chunky v různém pořadí se stejným seedem | Geometrie a hraniční spoje jsou shodné |
| T13 | Opustit část města a vrátit se | Stejná geometrie, vybraný loot zůstane vybraný |
| T14 | Prchající hráč překročí hranici chunku | Hrozba se neresetuje, blízké zombie pokračují |
| T15 | Přejít do interiéru a vrátit se | Čas a stav runu jsou zachovány; nejsou znovu vytvořeny vybrané zásoby |
| T16 | Generovat desítky až stovky segmentů v dlouhém runu | Aktivní pracovní sada se nezvětšuje bez omezení |
| T17 | Restartovat run po smrti | Nový hráč, čas, statistiky, loot a AI bez starých stavů |
| T18 | Načíst neplatnou datovou definici | Jasná diagnostika, žádný nekontrolovaný pád |
| T19 | Při rozdílném FPS simulovat stejnou dobu | Konzistentní pohyb, cooldown a časování level-upu |
| T20 | Změnit hlasitost audio efektů na nulu | Akustické herní události a AI fungují nezávisle na hlasitosti reproduktorů |

Testy průběžně přidávat k novým systémům; ruční playtesty nenahrazují automatické testy determinismu, hraničních stavů a časování.

---

## 15. Pravidla vývoje

1. Nejprve funkční smyčka a hratelná verze, poté obsah, detailní grafika a optimalizace podle měření.
2. Jeden úkol nebo logická změna = přehledný commit. Nepushovat změny, které nebyly ani sestaveny, bez jasného označení.
3. Jednoduché řešení před abstrakcí; oddělovat renderování, vstup a herní logiku.
4. Neladit hodnoty zbraní zakódované na mnoha místech; používat jednotná pravidla.
5. Každá dokončená fáze zanechá spustitelnou verzi.
6. Nový systém musí mít definované chování v Normal, Dark, v pauze a při restartu, pokud se ho tyto stavy týkají.
7. Neodstraňovat či nepřidávat zásadní herní mechaniky bez aktualizace tohoto dokumentu.
8. Nepřebírat konkrétní grafiku, zvuk, kód, mapy ani rozhraní existujících her bez odpovídajícího oprávnění. Inspirace žánrem nemá vést ke kopii.
9. Udržovat README s ověřenými příkazy pro build a spuštění. Technické revize a designová rozhodnutí je možné rozepisovat do docs/.
10. Zaškrtávat úkoly až po splnění a ověření jejich kritérií.

### Navržené pojmenování commitů

```text
feat: initialize game application
feat: add isometric world projection
feat: implement player movement and collisions
feat: add automatic and manual aiming
test: verify level-up pauses simulation
fix: preserve street connections across chunks
docs: update game design and roadmap
```

---

## 16. Otevřené designové otázky

Níže uvedené body jsou zatím rozumnými návrhy, nikoli definitivními závazky.

| Otázka | Pracovní řešení | Rozhodnutí nejpozději |
| --- | --- | --- |
| Konečný název hry | BLACKOUT jako pracovní název | Před zveřejněním |
| Přesný úhel kamery a zoom | Čitelná ortografická pseudoizometrie | v0.1 |
| Přebíjení v Normal | Automatické po vyprázdnění + ruční R (k ověření) | v0.1 |
| Omezená munice | Zásoby v prostředí a nezávislá zbraň zblízka | v0.1/v0.4 |
| Pomocná mířidla v Dark | Žádné auto-aim; pouze čitelné zaměřovací UI | v0.2 |
| Přesná délka a dosah zorného kuželu | 110–120°, konfigurovatelné experimenty | v0.2 |
| Dosah a útlum hluku | Jednoduchý poloměr → překážky | v0.2 |
| Seed, ukládání a perzistence | Seed + změny chunků v rámci runu | v0.3 |
| Infekce po kousnutí | Zatím žádný samostatný systém; rozhodnout až po playtestu | v0.5 |
| PvE události | Alarmy, požáry, shozy zásob jako pozdější obsah | v0.7+ |
| Evakuace a metaprogrese | Volitelná evakuace po přibližně 20–25 min, odemykání obsahu | v0.7+ |

Město, oba režimy, zvukové vlny, Screamer, vstup do vybraných budov, svižný survival bez hladu a žízně a pozastavený level-up nejsou součástí seznamu otevřených otázek — ty již patří mezi dohodnuté pilíře.

---

## 17. Bezprostřední další krok

První technický řez je ověřený na Linuxu: okno, kamera, izometrická čtvrť, pohyb s kolizemi, Walker a pistole. Hra běží v pevném kroku, podporuje pauzu a po smrti umožňuje nový run. Commit základu zůstává otevřený.

Časová progrese Fáze 1 je ověřená v Debug i Release. CTest pokrývá také smrt na hranici minuty, výběr po vyčerpání trvalých vylepšení a zásah překážky v prodlouženém dostřelu. V grafickém běhu Release se na čtyřech po sobě následujících úrovních ověřily klávesy 1, 2, 3 i kliknutí na řádek. Po každé volbě hra pokračovala. [Obrazovka po první přežité minutě](docs/screenshots/level-up.png).

Ve Fázi 1 zbývá mimo jiné Runner, boj zblízka a postupný růst obtížnosti.

---

*BLACKOUT · Game Design & Workplan · v0.1*
