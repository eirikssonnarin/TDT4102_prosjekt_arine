//spelet skal halde styr på eit par ulike objekt som seier noko om spelaren sin status på viss områder.
//Informasjonen lagret i desse objekta seier noko om poengscoren spelaren vil få etter ein gjennomkøyring av spelet,
//og i tillegg vil den bestemme korleis visse sekvenser av spelet vil foregå, altså er det desse objekta programmet
//bruker for å halde spelaren ansvarleg for sine tidlegare handlingar.
#pragma once
#include "AnimationWindow.h"
#include "widgets/TextBox.h"

class Poeng: public TDT4102::AnimationWindow {
private:
    TDT4102::Color farge;
    int moral;
    int suksess;
    bool jukser;
    std::array<TDT4102::TextBox,2> poeng_tekst;
public:
    Poeng(); //konstruktør
    std::array<TDT4102::TextBox,2> poeng_endring_tekst();
    void vis_poeng_endring();
    //funksjonar som endrer poengsum undervegs i spelet
    void endre_moral(int endring); 
    void endre_suksess(int endring);
};

