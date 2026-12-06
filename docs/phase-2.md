# Fra Hvor er til topografisk kart

Vurdert 2026-12-06. Dette er en mulighetsvurdering, ikke en implementert integrasjon.

## Konklusjon

En posisjon som brukeren kopierer ut av Hvor er/Apple Kart, kan konverteres
og overføres videre. Et statisk markert punkt i et topografisk kart er et
realistisk neste mål. En sømløs overgang direkte fra en person i Hvor er
krever at kildeappen tilbyr noe vi faktisk kan motta; det er ikke verifisert.

Jeg har ikke funnet et offentlig dokumentert API for å lese personposisjonene
som deles med deg i Hvor er. Ikke baser produktet på at Kartklar kan velge
et barn og abonnere på den personens Find My-posisjon. Betalt Apple Developer-
medlemskap løser ikke denne begrensningen. Apples offentlige Find My-utviklerside
handler om tilbehør/MFi, ikke et personposisjons-API.

Løpende oppdatering på et topografisk kart er teknisk mulig med en separat
posisjonskilde på barnets enhet og en mottaker som støtter oppdateringer.
Det er en annen løsning enn å bruke Hvor er som datakilde, og den er større
enn dagens konverterer. Ikke bygg egen sporing før denne avveiningen er tatt.

## To uavhengige integrasjoner

| Del | Dokumentert | Ikke verifisert |
|---|---|---|
| Hvor er → Apple Kart | Apples brukerveiledning beskriver «Veibeskrivelse» til en venn | Hvilke konkrete deledata akkurat dette målet gir på din iOS-versjon |
| Apple Kart → snarvei | Snarveier kan motta kartlenker, steder og tekst via delingsarket | At personmålet fra Hvor er deles med riktig koordinat, og uten ekstra manuell leting |
| Kartklar → NaVida | NaVida oppgir waypoint-import/eksport via GPX | Direkte koordinatlenke, automatisk kartvalg, automatisk fokus på punktet og refresh av samme punkt |
| Kartklar → annen topoapp | Topo GPS dokumenterer posisjonslenker og koordinatinntasting | En ferdig genererbar lenke fra Kartklar og faktisk åpning på din telefon |
| Løpende oppdatering | Core Location gir appen tilgang til den lokale enhetens posisjon, også i bakgrunnen med riktig oppsett | Hele kjeden fra barnets telefon til et flyttbart punkt i valgt topoapp |

## Minste nyttige flyt

1. Velg person i Hvor er og åpne målet i Apple Kart.
2. Del posisjonen til en snarvei, hvis denne typen sted faktisk kan deles.
   En snarvei kan vise innholdsgrafen slik at vi ser de reelle dataene.
3. Hent koordinaten fra delt sted/lenke eller fra den kopierte teksten som
   allerede fungerer. Hvis bare et skjermbilde er tilgjengelig, er lokal OCR
   et mulig ekstra forsøk; det må ikke forveksles med et Find My-API.
4. Åpne punktet i NaVida via en dokumentert mottaksmekanisme. Første kandidat
   er en GPX-fil med ett waypoint. Import er dokumentert, men antall trykk
   og oppførselen etter import må prøves på fysisk telefon.

En snarvei kan kanskje gjøre hele konverteringsdelen uten en egen app.
Kartklar er fortsatt nyttig som C++/imshell-forsøk, men vi bør ikke beholde
et ekstra appledd dersom målet løses enklere uten det.

GPX gir et øyeblikksbilde. Det etablerer ikke et abonnement, og gjentatt import
kan lage flere punkter. En eventuell kartlenke gir heller ikke automatisk live
oppdatering. `navida://` er omtalt brukt til kartlag fra URL, men det beviser
ikke at `navida://?lat=...` eller lignende finnes. Ingen slik URL skal gjettes.

## Løpende oppdatering

Det krever to ting samtidig:

- En kilde som leverer nye posisjoner med nødvendige tillatelser. Core Location
  på din telefon gir din posisjon, ikke barnets. En alternativ sender må kjøre
  på barnets telefon/enhet, med tydelig deling, bakgrunnsoppførsel og batteribruk.
- En kartmottaker som kan flytte samme markør når nye data kommer. Vanlig
  åpning av URL eller import av GPX beviser ikke at NaVida støtter dette.
  Muligheter er dokumentert live-lag i målappen eller et annet kartverktøy med
  slik støtte. Et eget kart i Kartklar er mulig, men en egen og større beslutning.

I en slik løsning må hvert punkt ha tidspunkt og helst nøyaktighet. «Siste
kjente posisjon» må ikke presenteres som en fersk GPS-måling. Nettdekning og
bakgrunnsregler gir ingen garanti for kontinuerlig oppdatering i skogen.
Ingen backend, sporingstjeneste, kjøp eller konto er opprettet for dette.

Uoffisielle Find My-klienter finnes, men krever private protokoller eller
macOS/UI-automatisering. De er ikke grunnlag for den enkle, dokumenterte og
Mac-uavhengige løsningen du har bedt om.

## Hva vi bør prøve før mer kode

På din iPhone, uten at Kartklar må være installert:

1. Lag en snarvei som tar imot «Alt» fra delingsarket og viser «Vis innholdsgraf».
2. Finn et personmål via Hvor er → Apple Kart. Undersøk om målet kan deles til
   snarveien og hvilke koordinater eller lenker den faktisk får. Bruk et kjent
   testpunkt og kontroller at målet ikke blir byttet til din egen posisjon.
3. Importer én GPX-waypoint-fil i NaVida. Kontroller at punktet vises og kan
   åpnes på ønsket topografisk kart. Noter antall nødvendige trykk.
4. Hvis direkte koordinatåpning fortsatt er ønskelig, be NaVida-utvikleren om
   dokumentasjon for URL/universal link/App Intents og eventuelle live-lag.
   Det er ikke sendt noen henvendelse på dine vegne.

Dette avklarer de to reelle usikkerhetene før vi lager share extension, en egen
URL-mekanisme eller posisjonsdeling. Ingen interaktiv iPhone-test er gjort her.

## Kilder

- [Apple: finn en venn og åpne veibeskrivelse i Kart](https://support.apple.com/guide/iphone/locate-a-friend-ipha24eb4a37/ios)
- [Apple: typer innhold Snarveier kan motta](https://support.apple.com/en-lamr/guide/shortcuts/apd7644168e1/ios)
- [Apple: Find My-utvikling for tilbehør](https://developer.apple.com/find-my/)
- [NaVida: utviklerens App Store-beskrivelse, GPX-waypoints og kartlag](https://apps.apple.com/us/app/navida/id356821974)
- [Topo GPS: posisjonslenker](https://www.topo-gps.com/add/point/)
- [Topo GPS: koordinater og markering på kart](https://www.topo-gps.com/ios/en/manual/html/coordinates/entering_coordinates.html)
- [Apple: posisjonsoppdatering i bakgrunnen](https://developer.apple.com/documentation/corelocation/handling-location-updates-in-the-background)
- [Eksempel på uoffisiell macOS-basert Find My-klient](https://github.com/omarshahine/findmy-cli)
