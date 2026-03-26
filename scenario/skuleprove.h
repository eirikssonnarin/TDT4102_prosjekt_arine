#pragma once

#include "AnimationWindow.h"
#include "widgets/Button.h"
#include "widgets/TextBox.h"
#include "widgets/TextInput.h"
#include <iostream>
#include <ostream>
#include <fstream>

class Skuleprove: public TDT4102::AnimationWindow { //AnimationWindow er public slik at me kan bruke AnimationWindow-funksjonane på Skuleprøve-objekt, t.d. i main()
private:
    int sporsmal_nr;
    std::filesystem::path spm_sti;
    std::ifstream hent_spm;
    std::array<std::string,5> sporsmal;
    static constexpr TDT4102::Point spm_pkt{100,100}; //punktet tekstboksen med spørsmålet tek utgongspunkt i (same for alle spørsmål)
    TDT4102::Point svaralt_pkt;
    static constexpr int sep{100}; //separasjon mellom boksanes utgongspunkt i y-retning
    static constexpr int boks_breidde{500};
    static constexpr int boks_høgde{100};

    std::array<bool,4> er_kant_farget;
    std::array<std::string,5> hent_neste_sporsmal();
    std::array<TDT4102::TextBox,5> lag_tekstboksar();
public:
    Skuleprove();
    void farg_kant_om_musepeker_på(int i);
    std::array<TDT4102::TextBox,5> spm_og_svaralt_boksar;
    TDT4102::Color farge;
};

void gjer_skuleprove();