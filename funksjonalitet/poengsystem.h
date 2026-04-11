//Denne klassen tar inn som argument .txt fila der fasit og svar er registrert etter at gjer_prove<Skuleprove>() eller gjer_prove<Obs_test>() har blitt køyrd. 
//Poengsummen til brukaren vurderast så, og skrivast til skjerm i nytt GUI-vindu.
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
    int maks_poeng_sum;
    std::array<std::string,2> fasit_og_svar;
    TDT4102::TextBox vis_poeng_res;

    std::array<std::string,2> hent_fasit_og_svar();
public:
    Poeng(std::filesystem::path fasit_og_svar_fil); //konstruktør
    TDT4102::TextBox poeng_sum_tekst();
    void vis_poeng_sum();
};

