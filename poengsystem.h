//spelet skal halde styr på eit par ulike objekt som seier noko om spelaren sin status på viss områder.
//Informasjonen lagret i desse objekta seier noko om poengscoren spelaren vil få etter ein gjennomkøyring av spelet,
//og i tillegg vil den bestemme korleis visse sekvenser av spelet vil foregå, altså er det desse objekta programmet
//bruker for å halde spelaren ansvarleg for sine tidlegare handlingar.
#pragma once
#include "AnimationWindow.h"
#include "widgets/TextBox.h"
#include <fstream>
#include <iostream>

class Poeng: public TDT4102::AnimationWindow {
private:
    std::ifstream hent_resultat;
    TDT4102::Color farge;
    int poeng_sum;
    //int suksess;
    int maks_poeng_sum;
    //bool jukser;
    std::array<std::string,2> fasit_og_svar;
    TDT4102::TextBox vis_poeng_res;

    std::array<std::string,2> hent_fasit_og_svar();
public:
    Poeng(std::filesystem::path fasit_og_svar_fil); //konstruktør
    TDT4102::TextBox poeng_sum_tekst();
    void vis_poeng_sum();
};

