#pragma once

#include "AnimationWindow.h"
#include "widgets/Button.h"
#include "widgets/TextBox.h"
#include "widgets/TextInput.h"
#include <iostream>
#include <ostream>
#include <fstream>

class Skuleprove: public TDT4102::AnimationWindow { //AnimationWindow er public slik at me kan bruke AnimationWindow-funksjonane på Skuleprøve-objekt, t.d. i main()
protected:
    int spm_nr;
    std::ifstream hent_spm;
    std::ofstream reg_svaralt; // ofstream for å registrere fasiten for kvart spørsmål hentet frå skuleprove_spm.txt
    std::vector<int> valde_svaralt; //registrerer kva svaralternativ brukaren vel undervegs i prøven
    std::array<std::string,5> sporsmal;
    void neste_side();

private:
    TDT4102::Point svaralt_pkt;
    TDT4102::TextBox spm_boks;
    std::array<bool,4> er_kant_farget;
    
    static constexpr TDT4102::Point spm_pkt{100,100}; //punktet tekstboksen med spørsmålet tek utgongspunkt i (same for alle spørsmål)
    static constexpr TDT4102::Point lever_pkt{100,300};
    static constexpr int sep{100}; //separasjon mellom boksanes utgongspunkt i y-retning
    static constexpr int boks_breidde{500};
    static constexpr int boks_høgde{100};
    //static constexpr int antal_sider{2};
    
    std::array<std::string,5> hent_neste_sporsmal();
    std::array<TDT4102::Button,4> lag_svaraltknappar();
    void lever();
    void reg_vald_svaralt();

    virtual void hent_ny_test() {
        //gjer ingenting
    }
    
public:
    Skuleprove(std::filesystem::path spm_sti = "C:/GitHub/TDT4102_prosjekt_arine/info_filer/skuleprove_spm.txt"
        , std::filesystem::path reg_sti = "C:/GitHub/TDT4102_prosjekt_arine/info_filer/skuleprove_resultat.txt");
    void farg_kant_om_musepeker_paa(int i);
    std::array<TDT4102::Button,4> svaralt;
    TDT4102::Button lever_prove;
    TDT4102::Button bla_om;
    TDT4102::Color farge;

    virtual void koyr_test() {
        //gjer ingenting
    }
};

template<typename T> void gjer_prove() //template-funksjon som handterer GUI av Skuleprove-klasse og "barn" av Skuleprove
{ 
    T prove;
    prove.setBackgroundColor(prove.farge.white_smoke);
    while (!prove.should_close()) {
        for (int i = 0; i<static_cast<int>(prove.svaralt.size()); i++) {
            prove.farg_kant_om_musepeker_paa(i);
            prove.koyr_test();
        }
        prove.next_frame();
    }
}