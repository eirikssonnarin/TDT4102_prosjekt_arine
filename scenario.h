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
    static constexpr int separasjon{100};
    static constexpr int boks_breidde{500};
    static constexpr int boks_høgde{50};

    std::array<TDT4102::TextBox,5> sporsmal_og_svaralt_boksar;
    std::array<std::string,5> hent_neste_sporsmal();
    std::array<TDT4102::TextBox,5> lag_tekstboksar();
public:
    Skuleprove();
};