#include "scenario.h"

Skuleprove::Skuleprove():
    AnimationWindow{}, //bruker standarkonstruktøren til AnimationWindow
    svaralt_pkt{spm_pkt},
    sporsmal_nr(0),
    spm_sti("./scenario_info/skuleprove_spm.txt"),
    hent_spm(spm_sti),
    sporsmal{hent_neste_sporsmal()},
    sporsmal_og_svaralt_boksar{lag_tekstboksar()}
    
    //svaralt1_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(1)},
    //svaralt2_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(2)},
    //svaralt3_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(3)},
    //svaralt4_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(4)}
{   
    
    //legg inn tekstboksane initialisert over
    TDT4102::Color farge;
    for (int i = 0; i<5; i++) {
        add(sporsmal_og_svaralt_boksar.at(i));
        sporsmal_og_svaralt_boksar.at(i).setBoxColor(farge.white);
    }
    //lag_tekstboksar();
}

std::array<std::string,5> Skuleprove::hent_neste_sporsmal() {
    std::array<std::string,5> spm;
    std::string spm_linje;
    std::getline(hent_spm,spm_linje);
    int første_char_indeks = 0;
    int registrerte_skiljer = 0;
    for (int i = 0; i < spm_linje.size(); i++) {
        if ((spm_linje[i]) == *";") {
            spm.at(registrerte_skiljer) = spm_linje.substr(første_char_indeks,i-første_char_indeks);
            første_char_indeks = i+1; 
            registrerte_skiljer += 1;
        }
    }
    std::cout << spm.at(0) << std::endl;
    std::cout << spm.at(1) << std::endl;
    return spm;
}

std::array<TDT4102::TextBox,5> Skuleprove::lag_tekstboksar() {
    TDT4102::TextBox spm_boks{spm_pkt,boks_breidde,boks_høgde,sporsmal.at(0)};
    svaralt_pkt.y += separasjon;
    TDT4102::TextBox svaralt1_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(1)};
    TDT4102::TextBox svaralt2_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(2)};
    TDT4102::TextBox svaralt3_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(3)};
    TDT4102::TextBox svaralt4_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(4)};
    std::array<TDT4102::TextBox,5> boksar{spm_boks,svaralt1_boks,svaralt2_boks,svaralt3_boks,svaralt4_boks};
    return boksar;
}
