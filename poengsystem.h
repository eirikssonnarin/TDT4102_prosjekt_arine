//spelet skal halde styr på eit par ulike objekt som seier noko om spelaren sin status på viss områder.
//Informasjonen lagret i desse objekta seier noko om poengscoren spelaren vil få etter ein gjennomkøyring av spelet,
//og i tillegg vil den bestemme korleis visse sekvenser av spelet vil foregå, altså er det desse objekta programmet
//bruker for å halde spelaren ansvarleg for sine tidlegare handlingar.
#pragma once

class Poeng {
private:
    int moral;
    int suksess;
    bool jukser;
public:
    Poeng(); //konstruktør

    //funksjonar som endrer poengsum undervegs i spelet
    void endre_moral(int endring); 
    void endre_suksess(int endring);
};

