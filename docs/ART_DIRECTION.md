# BLACKOUT — Art Direction

**Verze:** 1.0  
**Stav:** schválený vizuální směr  
**Datum:** 28. listopadu 2026  
**Vztah k WORKPLAN.md:** upřesňuje výtvarný směr a prostorové měřítko; nemění dohodnuté herní mechaniky.

> Černobílá mapa města se proměnila v architektonický model. Její ulice ožily, ale její obyvatelé už nejsou lidmi.

---

## 1. Základní vizuální myšlenka

BLACKOUT má vypadat jako **oživlá minimalistická kartografická mapa kombinovaná s geometrickým architektonickým plánem města**.

Výsledkem nemá být realisticky texturované 3D město, pixelartová aréna ani detailní komiksová ilustrace. Výtvarnou identitu vytváří kontrast mezi černými komunikacemi, bílými stavebními bloky, jednoduchou prostorovou geometrií a skutečnými lidskými postavami pohybujícími se po ulicích.

Herní mapa je současně vizuálem i čitelným prostorem pro taktické rozhodování. Každá ulice, průchod a překážka musí být rozeznatelná na první pohled.

Klíčová slova:

- monochromatická kartografie;
- architektonický půdorys a axonometrie;
- technické kreslení, geometrická přesnost;
- jednoduchá prostorová tělesa;
- reálné proporce městského prostředí;
- stylizované lidské sprity;
- maximální čitelnost při minimálním množství detailů.

**Designová zásada:** prostředí má být jednodušší než postavy a veškerý barevný akcent má mít význam.

## 2. Schválený referenční koncept

Schválený obrázek znázorňuje několik nepravidelných městských bloků v ortografickém izometrickém pohledu. Černé široké ulice se větví do užších komunikací a obklopují světlé ostrovy zástavby. Na nich stojí jednoduché bílé domy: kvádry se sedlovými střechami, komíny, jemnými tmavými hranami a světle šedými bočními plochami.

V centru scény je člověk v tmavě šedém kabátu s batohem, stojící v přirozené střelecké pozici. Po ulicích přicházejí skupiny zombie. Jeden výraznější Screamer vysílá několik soustředných, tlumeně červených zvukových vln.

Okolí doplňují střídmé geometrické objekty: kruhové náměstí, podstavcová socha, jednoduché stromy, lavičky, auta a betonové zátarasy. U jednoho vstupu je zlatavý symbol zásob. HUD používá ostré černé a bílé plochy, strohé písmo a minimum informací.

Schváleným směrem je poslední koncept s kvádrovými domy, jednoduchými střechami a komíny, nikoli dřívější detailně ilustrované město ani varianty s anonymními prostorovými figurkami.

Pro budoucí vývoj je vhodné originální referenční obrázek uložit také do projektu, např. jako `docs/reference/blackout_visual_target.png`. Obrázek je inspirací pro styl, nikoli pixelově závaznou šablonou kompozice.

## 3. Město

### 3.1 Povrch a uliční síť

Základní mapa používá světlé prostředí s černou sítí komunikací. Tlustší černé tahy představují hlavní silnice, tenčí tahy vedlejší ulice a průchody.

- Městské bloky mají nepravidelné polygonální tvary, které vznikají ze sítě ulic.
- Komunikace mohou být rovné, šikmé, mírně zakřivené či rozvětvené.
- Křižovatky, náměstí a úzké průchody musí být skutečnými prostorovými prvky, ne pouze dekorativní kresbou.
- Ulice mají různé šířky. Hlavní třída by měla umožňovat průchod hordy, ulička naopak vytvářet taktický bod.
- Chodníky tvoří nenápadný světlý lem komunikací.
- Zástavba není omezena na pravidelnou pravoúhlou mřížku.
- V mapě ponecháváme dostatek prázdného prostoru. Město nesmí být trvale zahlcené výtvarnými detaily.

Procedurální generátor vytváří geometrii i průchodnost; vzhled nemá být řešen použitím plochého obrázku města jako pozadí.

### 3.2 Budovy

Základní budova je jednoduchý **kvádr s geometrickou střechou a komínem**. Šikmá střecha je složena z několika čistých ploch. Boční stěny jsou světle šedé podle směru osvětlení. Hrany mohou být zvýrazněny tenkou grafitovou linkou.

Nepravidelný městský blok stále obsahuje jednotlivé rozeznatelné domy. Nemá se změnit v jeden obrovský bílý polygonální monolit.

Variace budov:

| Typ | Geometrie |
| --- | --- |
| Rodinný dům | Nízký kvádr, jednoduchá sedlová střecha, komín |
| Řadové domy | Navazující kvádry, střechy s odlišnou orientací |
| Bytový dům | Vyšší kvádr, plochá nebo jednoduchá sedlová střecha |
| Obchod | Nižší podlouhlý kvádr, zřetelný vstup |
| Radnice | Větší symetrický objem, případně jednoduchá věž |
| Nemocnice | Větší členěný soubor kvádrů, diskrétní identifikace |
| Průmyslový sklad | Široký kvádr s plochou nebo nízkou střechou |

Většina fasád je zcela čistá. Okna, dveře a jiné detaily přidáváme pouze v případě, že mají herní nebo orientační význam. Vstup do hratelného interiéru musí být rozeznatelný.

**Nepoužívat:** realistické textury cihel, střešní tašky, členité ozdobné fasády, detailní okenní rámy, fotorealistické osvětlení, rozsáhlé fasádní dekorace.

### 3.3 Objekty a veřejný prostor

Objekty navrhujeme jako geometrické symboly s mírným prostorovým efektem.

| Objekt | Vizuální pojetí |
| --- | --- |
| Listnatý strom | Koule nebo kruhová koruna, jednoduchý kmen |
| Jehličnan | Kužel či jednoduchý geometrický jehlan |
| Lavička | Několik podélných hranolů nebo čistá kontura |
| Automobil | Jednoduchý stínovaný kvádrový tvar s rozpoznatelným obrysem |
| Sloupek | Úzký svislý válec nebo hranol |
| Betonová zátarasa | Nízký světlý lichoběžníkový hranol |
| Socha / pomník | Jednoduchý podstavec a rozpoznatelná silueta |
| Přechod | Několik krátkých světlých pruhů na černé silnici |
| Dvory a parky | Světlé plochy, tenké cesty, minimum objektů |

Tyto prvky pomáhají hráči orientovat se a zpestřují zástavbu. Rutinní uliční nábytek nesmí být detailnější než hlavní postavy.

## 4. Kamera, izometrie a měřítko

### 4.1 Projekce

- Pevný ortografický či pseudoizometrický pohled, nikoli perspektivní kamera.
- Vyšší úhel pohledu, aby byla čitelná uliční síť a půdorysy.
- Pohled společný pro budovy, postavy, vozidla, značky a efekty.
- Jednotný směr vržených stínů.
- Kamera sleduje postavu; hráč vždy vidí několik únikových cest a okolních křižovatek.
- Město musí působit jako souvislý rozlehlý prostor, nikoli jako malý model postavený kolem několika postav.

Přesný úhel a zoom stanovíme podle skutečného hratelného prototypu. Referenční obrázek dává směr, nikoli závaznou matematickou projekční matici.

### 4.2 Poměr postav a budov

Proporce mají odpovídat skutečnému městu. Domy musí být vůči člověku znatelně větší, automobily realisticky dlouhé a silnice dostatečně široké.

Navržené výchozí referenční rozměry ve světových jednotkách (1 jednotka = 1 metr):

| Prvek | Rozměr |
| --- | --- |
| Dospělý člověk / běžná zombie | Výška cca 1,7–1,9 m |
| Běžný dům | Výška včetně střechy cca 6–10 m |
| Vícepodlažní budova | Výška cca 9–15 m |
| Osobní automobil | Délka cca 4–5 m |
| Úzký průchod | Šířka cca 2–3 m |
| Běžná obousměrná ulice | Šířka vozovky cca 6–8 m |

Hodnoty jsou orientační herní baseline, nikoli přesná stavební norma. Proporce se řeší ve světových souřadnicích; velikost ve výsledném obrázku závisí na projekci.

Nezvětšovat postavu nepřiměřeně jen kvůli čitelnosti sprite. Místo toho používat dobrou siluetu, kontrast, omezenou míru grafických detailů, přirozené animace, kontaktní stín a případně přizpůsobit kameru.

## 5. Hráč a zombie

### 5.1 Hráč

Schválený přeživší má podobu plnohodnotného lidského isometrického sprite, přibližně realistické proporce, tmavý kabát či bundu, batoh a viditelnou zbraň. Provedení je stylizované, graficky čitelné, nikoli fotorealistické.

Na rozdíl od minimalistických budov může být postava o něco detailnější.

- Jasně čitelná silueta.
- Tmavě grafitový oděv, šedé doplňky; kontrast na černé silnici zajistí světlé hrany a lokální světlejší plochy.
- Přirozený postoj člověka.
- Viditelná orientace těla a zbraně.
- Střelecké a pohybové animace, později animace přebíjení, zranění a smrti.
- Malý kontaktní stín a případně střídmý světlý prstenec pod nohama.

Hráč nesmí být ikonou, pouhým bodem, obdélníkem, generickou figurkou ani nepřiměřeně velkou karikaturou.

### 5.2 Zombie

Zombie mají být graficky příbuzné hráči, ale zjednodušenější a více anonymní. Vycházejí z lidské siluety. Základem jsou skutečné postavy s hlavou, tělem a končetinami, nikoli bílé figurky nebo kostlivci.

- Tlumené odstíny šedé, místy světlejší kůže.
- Jasný obrys a čitelná silueta na tmavé vozovce.
- Asymetrické, shrbené nebo nepřirozené držení těla.
- Omezené kreslení tváří a záhybů oděvu.
- Menší vizuální důraz než u hlavního hrdiny.
- Drobné varianty oblečení, postavy a animací pro přirozený vzhled hordy.
- Rozlišitelné typy zombie primárně podle tvaru těla, pohybu a chování.

| Typ | Orientační vizuální rozlišení |
| --- | --- |
| Walker | Mírný předklon, nepravidelná chůze, ruce před tělem |
| Runner | Výrazný předklon, štíhlejší silueta, prudké pohyby |
| Screamer | Rozpřažené paže, zakloněná hlava, výrazná animace křiku |
| Brute | Širší a mohutnější tělo, těžkopádný krok |
| Crawler | Nízká horizontální silueta |
| Armored | Rozpoznatelné ochranné prvky a těžší obrys |

Specifické návrhy jednotlivých typů jsou pracovní vodítka. Nové sprity budeme hodnotit v reálném měřítku během hry. Není nutné, aby detailní sprite vypadal zajímavě jen při zvětšení na půl obrazovky.

**Vyvarovat se:** anonymních hladkých 3D figurek připomínajících panáčky, kostlivých nebo přehnaně detailních inkoustových postav, velkých hlav, výrazně barevného pixel artu, komiksové přehnanosti a rušivých kontur.

### 5.3 Společné pravidlo

Postavy a město nemusejí mít shodnou míru detailu, ale musejí sdílet jednu projekci, směr osvětlení, monochromatický grafický jazyk a prostorové měřítko. Postava má vypadat jako přirozená součást města.

## 6. Barvy a materiály

Schéma tvoří téměř výhradně černá, bílá a šedá s malým množstvím účelové barvy. Následující HEX hodnoty jsou výchozí paletou odvozenou z konceptu k doladění při renderování; nejde o přímý odběr každého pixelu referenčního obrázku.

| Barva | Orientační HEX | Použití |
| --- | --- | --- |
| Lomená bílá | #F4F2F0 | Země, střechy, světlé plochy |
| Světlá šedá | #E1DEDB | Boční plochy budov |
| Stínová šedá | #B8B5B2 | Stínování, geometrické objekty |
| Grafitová | #363536 | Kontury, oděv, UI |
| Téměř černá | #262627 | Komunikace |
| Tlumená vínová | #8E3038 | Krev a nebezpečný hluk |
| Matná jantarová | #D69B47 | Loot, významný vstup, interakční značka |
| Tmavá mlha | #373739 | Neviditelné oblasti v Dark (pracovní návrh) |

Plochy jsou převážně jednobarevné a matné. Osvětlení řešíme několika diskrétními odstíny; nejsou zapotřebí složité materiály, odlesky ani detailní textury.

Červenou nepoužíváme k dekoraci. Vyhrazuje se pro nebezpečí, krev, zranění a důležité zvukové události. Jantarová upoutává pozornost k dostupné odměně či interakci. Význam kritických informací se současně komunikuje tvarem nebo animací, nejen barvou.

## 7. Herní efekty

### 7.1 Zvukové vlny

Zvuková vlna je jeden z hlavních vizuálních motivů BLACKOUT.

- Tenké soustředné kružnice na rovině světa, v izometrické projekci odpovídající elipsám.
- Krátká animace rozpínání od místa vzniku zvuku.
- Postupné zeslabování průhlednosti.
- Větší intenzita znamená výraznější dosah a čitelnější signál.
- Screamer vysílá několik tlumeně červených pulzů.
- Vlny nepřekrývají čitelnost mapy ani postav.
- Vykreslený dosah odpovídá hernímu akustickému systému v souladu s WORKPLAN.md.

### 7.2 Střelba a zranění

- Krátký světelný záblesk u hlavně, bez velké exploze efektů.
- Střídmá stopa výstřelu.
- Jemný vizuální zásah nebo krátký pulz na cíli.
- Malé tmavě červené skvrny krve na komunikaci.
- Stopy boje mají smysl i jako dočasné vizuální zaznamenání předchozího pohybu hráče.

Nechceme barevné ohňostroje, desítky čísel poškození, nadbytečné particle efekty ani výrazně brutální zobrazení.

## 8. HUD a uživatelské rozhraní

HUD je strohý, funkční a kontrastní. Inspiruje se architektonickým značením, technickými dokumenty a navigační grafikou.

| Umístění | Obsah ve schváleném konceptu |
| --- | --- |
| Levý horní roh | Malý nápis BLACKOUT s drobným červeným akcentem |
| Horní střed | Čas přežití, level a tenký ukazatel postupu |
| Levý dolní roh | HP s jednoduchou vodorovnou lištou |
| Pravý dolní roh | Silueta zbraně, munice a stav AUTO / MANUAL |
| Herní svět | Občasná malá značka odměny nebo vstupu |

Černé nebo grafitové plochy, bílé bezpatkové písmo, ostré linie a diskrétní akcenty. HUD nezabírá podstatnou část herního prostoru. Schválený screenshot je kompoziční vodítko — finální umístění a typografii lze upravit podle hratelnosti.

Nevytvářet výrazně zdobené rámečky, metalické fantasy panely, skleněné karty, neonové gradienty ani množství permanentních ikon.

## 9. Dark mode (odvozený vizuální směr)

Schválený referenční obrázek zachycuje Normal mode. Dark mode zachová stejné objekty, mapu, projekci a měřítko, ale obraz bude omezen skutečným zorným polem hráče.

- Viditelná část světa zachovává černobílý kartografický kontrast.
- Prostor mimo směrový výhled tmavne do grafitové a tmavě šedé.
- Pozorované statické tvary města mohou být utlumenou paměťovou kresbou.
- Aktuálně neviditelné zombie a loot se nevykreslují.
- Překážky zorné pole geometricky ořezávají.
- Zvukové signály mimo dohled poskytují pouze informaci dostupnou sluchu, nikoli plný pohled na skrytou postavu.
- Značení režimu zobrazuje MANUAL; automatické míření zde není možné.

V Dark nejde o pouhý tmavý filtr ani o změnu barevného tématu. Graficky musí být okamžitě jasné, která část mapy je momentálně viditelná.

## 10. Implementační zásady

Výtvarný styl záměrně umožňuje procedurální tvorbu velkého města bez nutnosti ručně vyrábět tisíce unikátních modelů.

1. Geometrii ulic generovat z předpisu mapy a hraničních napojení chunků.
2. Budovy vykreslovat z parametrických půdorysů, výšek a několika základních druhů střech.
3. Rozlišit herní geometrii kolizí od vykreslované výšky.
4. Zajistit správné hloubkové řazení. Pokud vysoká budova zakryje hráče, použít střídmé zesvětlení či obrys, aniž by Dark režim odhaloval skryté informace.
5. Postavy reprezentovat sprite assety oddělenými od herních statistik a AI.
6. Rozměry assetů odvozovat od společného světového měřítka.
7. Držet společnou paletu, jednotný směr osvětlení a konstantní stylistickou míru detailu.
8. Neimplementovat plně realistický 3D render jen kvůli ilustraci. Pseudoizometrická projekce geometrických tvarů a sprite rendering jsou vhodným výchozím řešením.

Tento dokument neurčuje, zda bude sprite vytvořen ručně, vyrenderován z jednoduchého 3D modelu nebo vygenerován jiným postupem. Rozhodující je výsledný vzhled a soulad s referencí.

## 11. Kontrola vizuální kvality

Před uzavřením příslušné vývojové fáze porovnat screenshot ze skutečné hry se schváleným konceptem a ověřit:

- [ ] Město okamžitě působí jako černobílá kartografická či architektonická mapa.
- [ ] Ulice jsou nepravidelné, různě široké, čitelné a tvoří souvislou síť.
- [ ] Jednotlivé budovy jsou jednoduché kvádry s geometrickými střechami a podle typu komíny.
- [ ] Většina fasád zůstává bez detailů.
- [ ] Proporce lidí, aut, ulic a budov působí věrohodně.
- [ ] Hráč má rozpoznatelnou lidskou siluetu a je čitelný na černé komunikaci.
- [ ] Zombie nepůsobí jako figurky nebo kostlivci; jejich pohyb a siluety vyjadřují jejich funkci.
- [ ] Hloubkové řazení a stíny podporují čitelnost prostoru.
- [ ] Zvukové vlny jsou jasné, ale neruší pohyb ani mapu.
- [ ] Barvy se používají výhradně střídmě a významově.
- [ ] HUD je čistý a minimalistický.
- [ ] Dark mode zachovává stejný vizuální jazyk a neprozrazuje skryté entity.
- [ ] Celkový vizuál je originální, konzistentní a technicky dosažitelný.

---

### Stručné zadání pro tvůrce grafiky a implementaci

Vytváříme stylizované izometrické zombie survival město, které působí jako černobílý urbanistický plán převedený do jednoduché prostorové geometrie. Černé komunikace tvoří organickou síť mezi světlými stavebními bloky. Domy jsou jednotlivé bílé kvádry s jednoduchými střechami, komíny, tenkými obrysy a jemnými šedými stíny. Prostředí doplňují jednoduché geometrické objekty, nikoli realistické textury. Obyvatelé města mají skutečné lidské proporce a pohybují se ve věrohodném měřítku vůči domům a ulicím. Přeživší je detailnější, stylizovaný isometrický sprite s tmavým oděvem a viditelnou zbraní; zombie jsou zjednodušené šedé lidské postavy odlišené siluetou a nepřirozenými animacemi. Barva je vyhrazena informaci: tmavá červená pro nebezpečí a akustické pulzy, jantarová pro odměny. Vizuál musí zůstat přehledný, minimalistický, geometrický a čitelný i při stovkách nepřátel.

*BLACKOUT · Art Direction · v1.0*
