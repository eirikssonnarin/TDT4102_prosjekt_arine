DOKUMENTASJON


Om prosjektet:

Prosjektet gir funksjonalitet for at brukar kan gjennomføre ein fleirvalsprøve i eit GUI-vindauge. Det er to typer testar; ved å køyre gjer_prove-templaten med Skuleprove-klassen som typename får brukaren ein "rein" spørsmål-og-svar type prøve, medan dersom ein køyrer templaten med Obs_test-klassen, (som arver frå Skuleprove,) som typename får ein ein prøve der spørsmålet er knyttet til ein visuell animasjon som visast i same vindauget.

Prosjektet tek utgongspunkt i Blank Project prosjekttemplaten som er gitt i faget. Ressursar brukt for å gjennomføre prosjektet er forelesningar,øvingar og infobanken i faget, StackOverflow og liknande nettsider, samt tolking/lesing av AnimationWindow-kode. Det er ikkje brukt noko form for AI-verktøy.


Programmets struktur:

I main.cpp køyrast funksjonstemplaten gjer_prove definert i skuleprove.h. Då opprettast GUIen slik at brukaren kan gjennomføre den aktuelle prøven. Etter kvar gjennomkøyring av gjer_prove opprettast ein instans av Poeng-klassen slik at brukaren kan sjå poengsummen sin etter gjennomført prøve.

I mappa funksjonalitet finn me filane skuleprove.cpp/.h, observasjonstest.cpp/.h og poengsystem.cpp/.h der dei aktuelle eigendefinerte objekta ligg. 
skuleprove.cpp/.h definererer klassen Skuleprove, som arver frå AnimationWindow. Den les spørsmål, svaralternativ og fasit frå ein .txt-fil og let brukaren trykkje på det svaralternativet dei vil før dei går vidare til neste spørjesmål. fasit og valde svaralternativ vert lagra i ein ny .txt-fil slik at resultatet kan aksesserast etter at Skuleprove-instansen har vorte destruert. I skuleprove.h finn me også funksjonstemplaten gjer_skuleprove som kan ta inn ein skuleprove-liknande type (typen må innehalde medlemsfunksjonar som samsvarer med dei som brukast i funksjonen). Denne templaten handterer sjølve opprettinga og køyringa av GUIet.
poengsystem.cpp/.h definerer klassen Poeng, som arver frå AnimationWindow. Poeng tek inn resultatet frå ein prøve i form av ein .txt-fil og oppretter eit GUI med ein tekstboks der poengsummen brukaren fekk på den aktuelle prøven står.
observasjons_test.cpp/.h definerer klassen Obs_test, som arver frå Skuleprove. Obs_test les frå ein ekstra .txt-fil som gir informasjon om animasjonar som skal spelast i same GUI som det relevant spørsmålet. Animasjonane består av figurar som dukker opp og forsvinner i løpet av eit 5 sekunders vindauge.Brukaren kan spele av animasjonen på nytt eit vilkårleg antal gonger. For å oppnå denne effekten overrider Obs_test funksjonaliteten av dei virtuelle funksjonane hent_ny_test() og koyr_test() frå Skuleprove (gjer ingenting i Skuleprove) som opptrer henholdsvis i medlemsfunksjonen Skuleprove::hent_neste_sporsmal() og gjer_prove()-templaten.

I mappa ikkje_til_vurdering_kode finn ein Stopwatch.h og Stopwatch.cpp, som er hentet frå øving 9, og er ikkje skrive av meg. Koden i desse filane skal altså ikkje vurderast, men eg tenkte at det er rimeleg at eg kan bruke funksjonaliteten frå Stopwatch-klassen, i og med at me har gjort det aktivt tidlegare i semesteret.

I mappa info_filer finn me .txt-filane som brukast i programmet. Det er formatert på ein spesifikk måte slik at programmet kan lese ut informasjonen.
Kvar linje av filane som ender med _spm.txt inneheld all info som trengs for eit enkelt spørsmål, og formatet av linjene er:
Heiltal som representerer kva svaralternativ som er riktig;Spørsmål;Svaralternativ 1;Svaralternativ 2;Svaralternativ 3;Svaralternativ 4;
Antalet svaralternativ kan vere mindre enn 4. På siste linja i _spm.txt filane står det berre "ferdig".

Fila som slutter på _anim.txt er skrive slik at kvar linje enten representerer ein figur, eller eit skilje mellom ulike animasjonar. 
om det kun står "test over" fortel det programmet at det ikkje er fleire figurar å lage for det spesifikke spørsmålet.Figurlinjene er på formen:
figurfarge;figurtype;starttid (når figuren først vises);sluttid (når figuren slutter å vises);x-koordinat,y-koordinat,;størrelseparameter;
men formatet av figurlinjene er forskjellig utifrå kva figurtype det er, t.d. har trekantar tre sett med koordinater og inga størrelseparameter. Det skyldast at AnimationWindow-funksjonane draw_circle,draw_triangle og draw_rectangle tar inn forskjellige argumenter.

Filer som slutter med _res.txt eller _resultat.txt er filane der fasit og valde svaralternativ frå prøven ligg lagra etter ein gjennomkjøyring av gjer_prove. Desse filane er standard inputargument for Poeng sin konstruktør. filane har berre ein linje, og er på formen fasit1fasit2fasit3;svar1svar2svar3, der fasitx er eit heiltal som representerer kva alternativ som er det riktige, og svarx er eit heiltal som representerer kva svaralternativ brukaren valde.

Ein viktig funksjon i Skuleprove er neste_side(), som nytter seg av hent_neste_sporsmal() til å hente nytt spørsmål frå .txt-fil og endrer spørjesmål-tekstboks og svaralternativ-knapper, i tillegg til å tolke når proven er ferdig slik at bruker kan få levere.
I Obs_test er det hent_ny_test() som les frå .txt-fil med figurar, medan Obs_test::tolk_figur_spesifik tolkar og teikner sjølve figurane. Her nytter me oss av Stopwatch-klassen.


unntakshandtering:
programmet har ein try-catch blokk i Obs_test::tolk_figur_spesifik() som fanger opp dersom figurane er konfigurert feil i obs_test_anim.txt fila, og ein try-catch blokk i Skuleprove::neste_side() som fanger opp dersom det mangler ein linje i aktuell _spm.txt-fil som fortel at proven er ferdig (eller dersom det lesast ein annan tom linje). Begge desse try-catch blokkane handterer ein std::out_of_of_range exception. For feilkonfigurert figur vil programmet handtere det ved å gå til neste spørjesmål med neste_side() funksjonen, medan for manglende "ferdig"-linje vil programmet handtere det ved å køyre lever() funksjonen, som avslutter prøven. Den siste av desse try-catch blokkene slår ikkje ut for Obs_test, pga programmet les linja for animasjonen før det slår ut, så eg implementerte ein if-setning i Obs_test::hent_ny_test som leverer prøven viss det hentast ein tom linje frå animasjons-.txt-fila. Den vil slå ut både om .txt-fila med spørsmål mangler "ferdig"-linje eller om .txt-fila med animasjon har for få "test over" linjer, relativt til antal spørjesmål.
Svakheit med unntakshandteringa mi er at fasit og svar for spørjesmål som hoppas over framleis skrivast til resultat-fil, altså blir sluttpoengsummen litt feil mtp. at brukar eigentleg ikkje har svart på det gitte spørjesmålet.




REFLEKSJONSNOTAT

Eg startet prosjektet med å berre ville utforske funksjonaliteten i AnimationWindow litt, så når eg byrja å lage Skuleprove-klassen så visste eg ikkje at det var det eg skulle byggje vidare på for å få gjort heile prosjektet. Poeng var faktisk den første klassen eg byrja å lage, men i starten hadde eg tenkt at den skulle handtere nokon stats undervegs i eit spel, noko som endra seg etterkvart når eg fann ut at eg skulle lage Obs_test som arva frå Skuleprove, og la det vere prosjektet mitt. Sjølve spørjesmåla er litt sånn tullete spørjesmål som eg skreiv berre for å ha nokon, så ikkje legg for mykje vekt på det.
Sånn som programmet mitt endte opp var det eigentleg ganske unødvendig å ha Poeng-klassen, kunne jo ha skrive poengsummen i ein tekstboks i Skuleprove sjølv i staden, men sidan eg allereie hadde lagd ein Poeng-klasse så blei det på denne måten.
For å få funksjonaliteten i Obs_test til å funke så måtte eg gå tilbake og lage eit par virtuelle funksjonar i Skuleprove som kunne verte overrida, og det funka veldig bra som ein løysing.
Eg har brukt ein del tid på feilsøkjing, (t.d. så hadde eg litt trøbbel pga eg ikkje hadd forstått korleis rekkjefølgen i ein initialiseringsliste funka før prosjektet,) og eg brukte nok unødvendig mykje tid på å lese koden i sjølve animationwindow-biblioteket, sidan å bruke dei tinga eg fant utav som låg nokre lag inn i koden ville krevje t.d. at eg endra nokon funksjonar der frå private til protected eller liknande, og eg var redd for at å tukle med biblioteket kunne få uante konsekvenser, så eg sa meg til slutt fornøgd med funksjonaliteten i dei funksjonane som eg allereie hadde tilgong på. 
Eg føler sjølv at eg har skrive ein grei kode som viser ein del forståing og oppfyller alle krav til prosjektet.