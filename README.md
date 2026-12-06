# Kartklar – imshell proof of concept

C++20, CMake, Ninja og GoogleTest. Norsk posisjonstekst inn, tre koordinatformater ut.

```sh
# Ubuntu: engangsinstallasjon av systemavhengigheter
sudo apt-get install cmake ninja-build g++ gdb pkg-config libgtk-4-dev libepoxy-dev libgtest-dev just
just bootstrap
just build
just mobile
just test
```

`just run` åpner et større vindu. `just mobile` bruker 393 × 852 logiske piksler;
det emulerer ikke UIKit, touch eller skjermtastatur. `just check` kjører også en kort
GUI-røyktest og trenger tilgang til et grafisk skrivebord.
`just ide` åpner prosjektet i `/home/knutpett/src/qtcreator/build/qtc21/qtcreator/bin/qtcreator`.
`CMakePresets.json` definerer `linux-debug`: systemets GCC/GDB, Ninja, Debug,
tester og `compile_commands.json`. `just` og Qt Creator bruker samme `build/`.
Qt Creator 21 importerer presetet og får kjøreoppsettene **Kartklar mobil**
(`--mobile`, aktivt som standard) og **Kartklar desktop**. Bygg med Ctrl+B,
kjør med Ctrl+R og debug med F5. Unngå samtidige bygg fra IDE og terminal.
Hvis Qt Creator viser prosjektoppsett første gang, bruk **Kartklar Linux Debug**;
alle verdiene kommer fra presetet. Eksisterende IDE-innstillinger kan oppdateres
med **Build > Reload CMake Presets**. Lokale `.user`-filer lagres ikke i Git.
Binærnavnet `pocket_tasks` er foreløpig fra første oppsett.

De samme operasjonene uten `just`:

```sh
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug
```

## Eksempel

Inn: `59,54806° N, 9,81357° Ø`

| Format | Ut |
|---|---|
| Desimalgrader | `59.54806, 9.81357` |
| Grader og desimalminutter | `59° 32.8836' N, 9° 48.8142' E` |
| Grader, minutter og sekunder | `59° 32' 53.016" N, 9° 48' 48.852" E` |

Innformatene er desimalgrader med himmelretninger (norsk desimalkomma eller
punktum, Ø/E/W, N/S) eller fortegnede desimalgrader med punktum, adskilt med
komma eller semikolon. DMM/DMS er foreløpig bare utformater. Tvetydig tekst som
`59,54806, 9,81357` avvises. WGS84 er en forutsetning; appen transformerer ikke
mellom kartdatum eller projeksjoner. Utformatet med desimalgrader viser fem
desimaler. Flere desimaler i inndata avrundes i visningen; de gir ikke større
pålitelighet i den opprinnelige posisjonen.

Ingen nettverkskall, posisjonssporing eller lagring av koordinater. Kopiering bruker
systemets utklippstavle, som kan være tilgjengelig for andre apper og systemtjenester.
Direkte deling fra Hvor er og åpning i Navida er fase 2.

## Struktur

- `src/coordinates.*`: parsing og formatering uten GUI-avhengigheter.
- `src/coordinate_ui.*`: felles C++ GUI.
- `src/main.cpp`: Linux-oppstart og eksplisitte `--mobile` / `--smoke`-valg.
- `src/ios_main.mm`: liten UIKit-oppstart; krever Apple SDK på macOS.
- `tests/coordinates_test.cpp`: observerbar konverteringsoppførsel.
- `scripts/bootstrap.sh`: separat henting av fastlåst imshell/ImGui, ingen nedlasting i bygg.

## Verifisering 6. desember 2026

Faktisk testet på denne Linux-maskinen: Debug-bygg med GCC 15.2, GTK 4.22.4,
libepoxy 1.5.10, GoogleTest 1.17.0; 8/8 tester grønne. GUI-røyktest på fysisk
skrivebordsøkt avsluttet med `smoke: rendered frames`. Dette bekrefter oppstart
og rendering, ikke manuell klikk/paste/scroll eller iPhone-oppførsel.

Usignert iOS-bygg og simulatoroppstart er testet i GitHub Actions på macOS 15 /
Xcode 26.2, iPhone 16 / iOS 26.2. Skjermbildet er inspisert; det avdekket manglende
fonttegn for Unicode-primer, så utformatene bruker vanlige apostrofer og anførselstegn.
Signering, fysisk iPhone og TestFlight er foreløpig ikke testet.
Se [iOS-plan og engangsoppsett](docs/ios.md).

## iOS-simulator i CI

Workflowen `iOS simulator` startes manuelt med `just ios-build`. Den bruker
macOS 15 / Xcode 26.2, bygger uten signering og starter iPhone 16 / iOS 26.2.
Etter tre tegnede frames skriver appen et readiness-signal når den er startet
med `--smoke`. Jobben feiler hvis dette ikke kommer innen 60 sekunder.
Skjermbildet kontrollerer vi visuelt etter nedlasting; testen verifiserer ikke
at alle GUI-elementer ser riktige ut eller kan brukes med fingre.

```sh
just ios-build
just ios-status
just ios-logs RUN_ID
just ios-artifacts RUN_ID
```

Bildet heter `coordinates.png`. Artefakten inneholder også byggelogg,
simulatorlogg og verktøy-/enhetsversjoner, med sju dagers oppbevaring.
Samme operasjoner på macOS: `just bootstrap`, deretter `just ios-simulator`.
Linux kan starte CI, men kan ikke kjøre Apples simulator lokalt.

Ingen Apple-konto, API-nøkler eller sertifikater trengs for simulatorjobben.
Jobben har en sperre som hopper over macOS-kjøring på privat repo. Standard
GitHub-hostede runnere er gratis på offentlig repo. Ingen betalte runnere eller
tjenester er konfigurert.
Workflowen starter ikke automatisk ved push. `just ios-deploy` stopper med en
forklaring inntil signering og TestFlight er satt opp.

Xcode-versjon, simulatorversjon og kildeavhengigheter er eksplisitte. GitHubs
macOS-image, CMake og Actions-versjonstagger oppdateres av leverandøren;
bygget er derfor ikke fullt hermetisk. Jobben lagrer verktøyversjonene.

## Avgrenset GUI-forsøk

GUI-et bruker imshells ferdige `github-light`-tema og én innebygd font:
Lato Regular, 17 punkter (tittel 28). Kontroller er 44 punkter høye, med
20 punkters yttermarg og 12 punkters avstand. Layouten består fortsatt av
vanlige ImGui-kall og imshell-knapper; ingen egne widgets eller iOS-varianter.
Temaet følger foreløpig ikke automatisk systemets mørk/lys-innstilling, og
skriften følger ikke iOS Dynamic Type.

Fonten ligger uendret i `assets/fonts/` under SIL Open Font License 1.1.
Bygget bruker imshells eksisterende fontinnbygging; ingen fontnedlasting.
`Lato-OFL.txt` kopieres ved siden av Linux-binæren og inn i iOS-appbunten.
Ta med denne filen når Linux-binæren distribueres. Fontlisensen erstatter ikke
prosjektets MIT-lisens.

Se [mulighetsvurderingen for kartflyten](docs/phase-2.md) før videre integrasjon
med Hvor er eller NaVida.
