# Koordinater – imshell proof of concept

C++20, CMake, Ninja og GoogleTest. Norsk posisjonstekst inn, tre koordinatformater ut.

```sh
# Ubuntu: engangsinstallasjon av systemavhengigheter
sudo apt-get install cmake ninja-build g++ pkg-config libgtk-4-dev libepoxy-dev libgtest-dev just
just bootstrap
just build
just mobile
just test
```

`just run` åpner et større vindu. `just mobile` bruker 393 × 852 logiske piksler;
det emulerer ikke UIKit, touch eller skjermtastatur. `just check` kjører også en kort
GUI-røyktest og trenger tilgang til et grafisk skrivebord.
Åpne CMakeLists.txt i Qt Creator, velg systemets CMake/Ninja og Debug-konfigurasjon.
Kjør `pocket_tasks` med `--mobile` som argument. Binærnavnet er foreløpig fra første oppsett.

## Eksempel

Inn: `59,54806° N, 9,81357° Ø`

| Format | Ut |
|---|---|
| Desimalgrader | `59.54806, 9.81357` |
| Grader og desimalminutter | `59° 32.8836′ N, 9° 48.8142′ E` |
| Grader, minutter og sekunder | `59° 32′ 53.016″ N, 9° 48′ 48.852″ E` |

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

iOS-oppstarten, pakking, signering og TestFlight er foreløpig ikke testet.
Se [iOS-plan og engangsoppsett](docs/ios.md).
