# iOS: status, valg og neste steg

## Status

Linux-prototypen fungerer. Repoet ligger offentlig på `knutpett/kartklar`.
Workflowen `.github/workflows/ios.yml` er sperret på privat repo. På offentlig repo
bygger den en usignert simulatorapp og lagrer
skjermbilde og logger. Den startes manuelt og krever ingen Apple-konto.
Usignert iOS-simulatorbygg er verifisert på GitHub macOS 15 / Xcode 26.2.
Simulatoroppstart, tre tegnede frames og skjermbildefangst er også verifisert på
iPhone 16 / iOS 26.2. [Grønn CI-kjøring](https://github.com/knutpett/kartklar/actions/runs/47623523360).
Skjermbildet viste manglende fonttegn for Unicode-primer; tekstformatene bruker
derfor vanlige apostrofer og anførselstegn. Touch og skjermtastatur er ikke
interaktivt testet.
Ingen Apple-ressurser, signering eller TestFlight er etablert.

## Vurdering av imshell

Undersøkt lokal kildekode ved commit
`6014aa3be14ac390515e93e52698bee00a7b5bab` (2026-12-03), dokumentasjon og hello-eksempel.
Se `external/imshell/docs/platform-shell.md`, `platforms.md`, `accessibility.md`,
`roadmap.md`, `include/imshell/ios.h` og `src/ios/app.mm` etter bootstrap.

Reell implementasjon finnes for UIKit/Metal, safe areas, tastatur/IME,
berøringsgester, momentum-scrolling, native UIView og haptikk. iOS bruker
`RunUIKit`, og `App::create` må skje etter super i controllerens `loadView`.
Linux bruker GTK4/OpenGL. Prosjektet kompilerer ImGui-kjernen én gang selv.
Det er ingen QML, JavaScript eller webmotor i appen.

Rammeverket er ungt og i rask endring. Frys kildeversjonen og verifiser på telefon
før videre investering. Roadmap og AGENTS.md inneholder noen eldre statusbeskrivelser;
implementasjon og faktisk kjøring veier tyngre. Generell tilgjengelighetsstøtte
for ImGui-kontroller er fortsatt en plan, ikke implementert VoiceOver-støtte.
Native kontroller har andre egenskaper enn tegnede ImGui-kontroller.
Dynamisk skriftstørrelse, iOS-navigasjonsfølelse, norsk tekstinput, rotasjon,
inn/ut av bakgrunnen, tastatur-insets og faktisk energibruk er ikke målt her.
En smal desktopvisning kan ikke avklare dette.

Konklusjon: tilstrekkelig lovende for dette avgrensede forsøket; ikke dokumentert
modent nok til å love en fullverdig native mobilopplevelse. Ingen grunn til å
bytte rammeverk før første fysiske test. Hvis den feiler, vurder C++-alternativer
som Slint eller wxWidgets mot de samme kravene før en annen stack velges.

## Skyvalg

GitHub Actions er et naturlig førstevalg hvis kildekoden skal ligge på GitHub:
macOS-runner, CMake med Xcode-generator, xcodebuild archive og exportArchive,
og opplasting til App Store Connect. Linux trenger bare Git og GitHub CLI (`gh`).
Xcode-prosjektet genereres av CMake; det vedlikeholdes ikke som et eget prosjekt.
Ninja brukes lokalt; Xcode-generatoren er hensiktsmessig for arkiv/signering i CI.

Codemagic er et godt alternativ med integrert signering og distribusjon.
Deres åpne CLI kan også brukes på en GitHub-runner uten Codemagic-konto:
`app-store-connect fetch-signing-files BUNDLE_ID --type IOS_APP_STORE --create`,
`keychain initialize`, `keychain add-certificates`, `xcode-project use-profiles`,
`xcode-project build-ipa` og `app-store-connect publish` er dokumenterte kommandoer.
En stabil `CERTIFICATE_PRIVATE_KEY` må gjenbrukes mellom bygg; ny nøkkel per
kjøring kan fylle Apples sertifikatkvote. API-nøkkelen og sertifikatnøkkelen er
forskjellige hemmeligheter.

Fastlane er også egnet: match gjenbruker sertifikater/profiler fra kryptert lager,
og pilot laster opp til TestFlight. For én person gir det ekstra Ruby- og
lagringsoppsett; bruk én signeringsløsning, ikke begge. MCP gir ingen nødvendig
gevinst her. API-nøkkel/JWT brukes til App Store Connect; selve byggingen og
opplastingsverktøyene kjøres på macOS.

## Engangsoperasjoner før første iPhone-test

1. Du godkjenner eventuell Apple Developer Program-betaling og valgt skytjeneste.
   Ingen slike operasjoner er utført.
2. Meld inn Apple-kontoen (identitetskontroll, 2FA og avtaler). Registrer unik
   eksplisitt bundle ID og en app i App Store Connect, med samme ID.
3. Opprett en team-API-nøkkel med nødvendige rettigheter til sertifikater/profiler
   og opplasting. Kontroller Apple-roller og tilganger for kontoen. Last ned `.p8`
   én gang og oppbevar sikkert; ikke send den i chat eller legg den i repoet.
4. Opprett/velg GitHub-repo, velg kostnadsgrense, og legg nøkler i CI-secrets.
   Bruk beskyttet deployment-environment. Bundle ID, team ID og key ID er konfigurasjon;
   `.p8` og sertifikatets private nøkkel er hemmeligheter.
5. Fullfør iOS-pakkingen: appikon, scene-manifest, buildnummer og bundle-ID;
   generer Xcode-prosjektet og kjør først et usignert simulator/device-bygg.
6. Sett opp signeringskommandoene ovenfor med godkjent sensitiv tilgang. Opprett
   eller gjenbruk distribusjonssertifikat/profil automatisk. Ikke tilbakekall
   eksisterende sertifikater for å rydde plass uten å undersøke hva de brukes av.
7. Arkiver, eksporter og valider IPA. Last opp og vent på Apples behandling.
   Opprett intern TestFlight-gruppe med deg selv og automatisk byggdistribusjon.
   Installer TestFlight på telefonen. Eksterne testere kan utløse beta-review.
8. Test norsk paste, æøå/Ø, tastatur, Kopier i alle tre formatene, scrolling,
   bakgrunn/forgrunn, safe area og kart-appens tolkning på fysisk iPhone.

GitHub CLI er installert. SSH og API-tilgang til repoet er verifisert.
Token ligger utenfor repoet. Workflowen starter ingen macOS-runner på privat repo.
Kontoeier har godkjent offentlig synlighet.

## Kostnad og arbeidsflyt

Apple Developer Program: USD 99 per år, lokal valuta der tilgjengelig.
TestFlight-bygg varer opptil 90 dager, så også en privat app må bygges på nytt.
GitHub-pris for standard macOS-runner er oppgitt til USD 0,062/minutt utenfor
inkluderte kvoter; offentlig repo og private repoer har ulike vilkår.
Codemagic individuell konto oppgir 500 gratis M2-minutter per måned og deretter
USD 0,095/minutt. Kontroller pris og sett kostnadsgrense før aktivering.
Ingen betaling er aktivert av dette prosjektet.

Daglig: rediger/debug i Qt Creator, `just test`, `just mobile`, push valgt commit.
`just ios-build` starter simulatorworkflowen uten publisering. `just ios-status` og
`just ios-logs RUN_ID` viser CI-status og logger; `just ios-artifacts RUN_ID` henter
skjermbildet. `just ios-deploy` er foreløpig sperret med en tydelig feilmelding.
CI-logger er ikke telefonens runtime-logger. TestFlight gir ikke Linux-debugger
mot iOS-prosessen; iOS-spesifikke feil krever fjern-macOS/simulator, enhetslogger
eller krasjrapporter. Behold dSYM sammen med hvert distribuert bygg.

Bygg bruker kun Apple SDK på macOS-runner på Apple-maskinvare. Det er ikke hentet
Apple SDK til Linux. Aksept av Apples avtaler og skyleverandørens konkrete vilkår
gjenstår hos kontoeier; dette er ingen juridisk godkjenning av en uspesifisert tjeneste.

## Kilder undersøkt 2026-12-06

- [imshell kildekode](https://github.com/dunkbing/imshell)
- [Apple medlemskap](https://developer.apple.com/help/account/membership/program-enrollment/)
- [Apple avtaler](https://developer.apple.com/support/terms/)
- [TestFlight](https://developer.apple.com/help/app-store-connect/test-a-beta-version/testflight-overview/)
- [GitHub runner-priser](https://docs.github.com/en/billing/reference/actions-runner-pricing)
- [Codemagic priser](https://docs.codemagic.io/billing/pricing/)
- [Codemagic signering](https://docs.codemagic.io/yaml-code-signing/alternative-code-signing-methods/)
- [CLI fetch-signing-files](https://github.com/codemagic-ci-cd/cli-tools/blob/master/docs/app-store-connect/fetch-signing-files.md)
- [Fastlane match](https://docs.fastlane.tools/actions/match/)
