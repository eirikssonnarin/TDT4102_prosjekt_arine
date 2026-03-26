#include "skuleprove.h"

Skuleprove::Skuleprove():
    AnimationWindow{}, //bruker standarkonstruktøren til AnimationWindow
    svaralt_pkt{spm_pkt},
    sporsmal_nr(0),
    spm_sti("./scenario_info/skuleprove_spm.txt"),
    hent_spm(spm_sti),
    er_kant_farget{false,false,false,false},
    sporsmal{hent_neste_sporsmal()},
    spm_og_svaralt_boksar{lag_tekstboksar()}
    
    //svaralt1_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(1)},
    //svaralt2_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(2)},
    //svaralt3_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(3)},
    //svaralt4_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(4)}
{   
    
    //legg inn tekstboksane initialisert over
    for (int i = 0; i<5; i++) {
        add(spm_og_svaralt_boksar.at(i));
        spm_og_svaralt_boksar.at(i).setBoxColor(farge.white);
        spm_og_svaralt_boksar.at(i).setTextColor(farge.black);
    }
    spm_og_svaralt_boksar.at(0).setBorderColor(farge.white);
    //lag_tekstboksar();
}

std::array<std::string,5> Skuleprove::hent_neste_sporsmal() {
    std::array<std::string,5> spm;
    std::string spm_linje;
    std::getline(hent_spm,spm_linje);
    int forste_char_indeks = 0;
    int registrerte_skiljer = 0;
    for (int i = 0; i < int(spm_linje.size()); i++) {
        if ((spm_linje[i]) == *";") {
            spm.at(registrerte_skiljer) = spm_linje.substr(forste_char_indeks,i-forste_char_indeks);
            forste_char_indeks = i+1; 
            registrerte_skiljer += 1;
        }
    }
    std::cout << spm.at(0) << std::endl;
    std::cout << spm.at(1) << std::endl;
    return spm;
}

std::array<TDT4102::TextBox,5> Skuleprove::lag_tekstboksar() {
    TDT4102::TextBox spm_boks{spm_pkt,boks_breidde,boks_høgde,sporsmal.at(0)};
    svaralt_pkt.y += sep;
    TDT4102::TextBox svaralt1_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(1)};
    svaralt_pkt.y += sep;
    TDT4102::TextBox svaralt2_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(2)};
    svaralt_pkt.y += sep;
    TDT4102::TextBox svaralt3_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(3)};
    svaralt_pkt.y += sep;
    TDT4102::TextBox svaralt4_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(4)};
    std::array<TDT4102::TextBox,5> boksar{spm_boks,svaralt1_boks,svaralt2_boks,svaralt3_boks,svaralt4_boks};
    return boksar;
}

void Skuleprove::farg_kant_om_musepeker_på(int it) {
    TDT4102::Point mus_koord = get_mouse_coordinates();
    int x_diff = mus_koord.x-spm_pkt.x;
    int y_diff = mus_koord.y-(spm_pkt.y+it*sep);
    int markert = 0;
    bool inni_boks = ((x_diff >= 0) and (x_diff <= boks_breidde)) and ((y_diff >= 0) and (y_diff <= boks_høgde));
    if  (inni_boks) {
        markert = it;
        spm_og_svaralt_boksar.at(markert).setBorderColor(farge.red);
        er_kant_farget.at(it-1) = true;
    }
    else {
        if (er_kant_farget.at(it-1) == true) {
            spm_og_svaralt_boksar.at(it).setBorderColor(farge.black);
            er_kant_farget.at(it-1) = false;
        }
    }
    
}

void gjer_skuleprove() {
    Skuleprove prove;
    while (!prove.should_close()) {
        for (int i = 1; i<prove.spm_og_svaralt_boksar.size(); i++) {
            prove.farg_kant_om_musepeker_på(i);
        }
        prove.next_frame();
    }
    
}
