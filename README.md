# Kartklar

C++20-prototype som konverterer norsk koordinattekst til tre kopierbare formater.
GUI: imshell / Dear ImGui. Bygg: CMake, Ninja og GoogleTest.

## Skjermbilder

| Linux (`just mobile`) | iOS-simulator (iPhone 16) |
|---|---|
| ![Kartklar på Linux](docs/images/linux.png) | ![Kartklar i iOS-simulator](docs/images/ios.png) |

[iOS-kjøring med skjermbilde og logger](https://github.com/knutpett/kartklar/actions/runs/47625028116).

## Kom i gang på Linux

```sh
sudo apt-get install cmake ninja-build g++ gdb pkg-config libgtk-4-dev libepoxy-dev libgtest-dev just
just bootstrap
just mobile
```

| Kommando | Gjør |
|---|---|
| `just` | Vis kommandoene |
| `just build` | Bygg Debug |
| `just run` / `just mobile` | Kjør stort vindu / 393 × 852 |
| `just test` / `just check` | Enhetstester / også native tekstmarkering og GUI-røyktest |
| `just ide` | Åpne prosjektet i Qt Creator |
| `just ios-build` | Start usignert iOS-simulatorbygg i GitHub Actions |
| `just ios-status` / `just ios-logs RUN_ID` | Vis CI-status / logger |
| `just ios-artifacts RUN_ID` | Last ned skjermbilde og logger |

`just` og Qt Creator deler presetet `linux-debug` og byggemappen `build/`.
I Qt Creator: bruk **Kartklar Linux Debug**, bygg med Ctrl+B, kjør med Ctrl+R,
debug med F5. Mobilvisning er standard kjøreoppsett. Ved eldre prosjektoppsett:
**Build > Reload CMake Presets**. Ikke bygg samtidig fra IDE og terminal.

## Koordinater

`59,54806° N, 9,81357° Ø` gir blant annet `59.54806, 9.81357`.
Inn: desimalgrader med himmelretninger eller fortegn og desimalpunktum.
Ut: desimalgrader, grader/desimalminutter og grader/minutter/sekunder.
Forutsetter WGS84; ingen UTM- eller datumtransformasjon. Ingen nettverk eller
lagring av posisjoner. Kopiering bruker systemets utklippstavle. Vist tekst bruker markerbare GTK-/UIKit-kontroller;
kopierknappene er fortsatt snarveier. `just selection-check` tester delmarkering
og standard kopiering på Linux (krever skrivebordsøkt).

## Status

Linux-bygg, 8 tester og iOS-simulatoroppstart er verifisert.
GUI-et er en prototype; målet om native iOS-uttrykk er ikke oppnådd.
Touch, fysisk iPhone, signering og TestFlight er ikke verifisert.
Simulatorartefakter heter `ios-simulator-N` og beholdes i sju dager.
CI starter manuelt, bruker standard macOS-runner og er sperret på privat repo.
`just ios-deploy` er ikke aktivert.

- [iOS-oppsett, kostnader og begrensninger](docs/ios.md)
- [Hvor er → topografisk kart: muligheter og hindringer](docs/phase-2.md)

MIT-lisens. Den medfølgende Lato-fonten bruker [SIL OFL 1.1](assets/fonts/OFL.txt).
Ta med `Lato-OFL.txt` fra byggemappen ved distribusjon av Linux-binæren;
filen legges også i iOS-appbunten.
