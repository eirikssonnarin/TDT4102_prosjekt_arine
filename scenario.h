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
    static constexpr TDT4102::Point spm_tekst_pkt{100,100};
    TDT4102::Point spm_alt1_pkt;
    static constexpr int boks_breidde{500};
    static constexpr int boks_høgde{200};
public:
    Skuleprove();
    TDT4102::TextInput sporsmal_tekst;
    std::array<std::string,5> hent_neste_sporsmal();
};