#include "skuleprove.h"

Skuleprove::Skuleprove():
    AnimationWindow{}, //bruker standarkonstruktøren til AnimationWindow
    spm_nr{0},
    svaralt_pkt{spm_pkt},
    lever_prove{lever_pkt,boks_breidde,boks_høgde,"Lever prøve"},
    bla_om{{700,600},200,50,"neste spørjesmål"},
    spm_sti{"./scenario_info/skuleprove_spm.txt"},
    hent_spm{spm_sti},
    er_kant_farget{false,false,false,false},
    sporsmal{hent_neste_sporsmal()},
    spm_boks{spm_pkt,boks_breidde,boks_høgde, ""},//static_cast<std::string>(sporsmal.at(0))},
    svaralt{lag_svaraltknappar()}
    
    //svaralt1_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(1)},
    //svaralt2_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(2)},
    //svaralt3_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(3)},
    //svaralt4_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(4)}
{   
    this->spm_boks.setText(sporsmal.at(0)); //Workaround, sidan programmet ikkje ville la me setje inn teksten sporsmal.at(0) direkte i initialiseringslista for some reason.
    //legg inn tekstboks og knappar initialisert over
    add(bla_om);
    add(spm_boks);
    spm_boks.setBorderColor(farge.white);
    spm_boks.setBoxColor(farge.white);
    spm_boks.setTextColor(farge.black);
    for (int i = 0; i<4; i++) {
        add(svaralt.at(i));
        svaralt.at(i).setButtonColor(farge.white);
        svaralt.at(i).setButtonColorBorder(farge.white);
        svaralt.at(i).setButtonColorHover(farge.white);
        svaralt.at(i).setButtonColorActive(farge.white);
        svaralt.at(i).setLabelColor(farge.black);
    //add(lever_prove);
    //lever_prove.setVisible(false);

    //gir knappane funksjonalitet
    bla_om.setCallback(std::bind(&Skuleprove::neste_side,this));
    lever_prove.setCallback(std::bind(&Skuleprove::lever,this));
    }
}

std::array<std::string,5> Skuleprove::hent_neste_sporsmal() {
    std::array<std::string,5> spm;
    std::string spm_linje;
    std::getline(hent_spm,spm_linje);
    if (spm_linje == std::string("ferdig")) {
        spm.at(0) = spm_linje;
        return spm;
    }
    int forste_char_indeks = 0;
    int registrerte_skiljer = 0;
    for (int i = 0; i < int(spm_linje.size()); i++) {
        if ((spm_linje[i]) == *";") {
            spm.at(registrerte_skiljer) = spm_linje.substr(forste_char_indeks,i-forste_char_indeks);
            forste_char_indeks = i+1; 
            registrerte_skiljer += 1;
        }
    }
    return spm;
}

std::array<TDT4102::Button,4> Skuleprove::lag_svaraltknappar() {
    svaralt_pkt.y += sep;
    TDT4102::Button svaralt1_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(1)};
    svaralt_pkt.y += sep;
    TDT4102::Button svaralt2_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(2)};
    svaralt_pkt.y += sep;
    TDT4102::Button svaralt3_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(3)};
    svaralt_pkt.y += sep;
    TDT4102::Button svaralt4_boks{svaralt_pkt,boks_breidde,boks_høgde,sporsmal.at(4)};
    std::array<TDT4102::Button,4> knappar{svaralt1_boks,svaralt2_boks,svaralt3_boks,svaralt4_boks};
    return knappar;
}

void Skuleprove::farg_kant_om_musepeker_på(int it) {
    TDT4102::Point mus_koord = get_mouse_coordinates();
    int x_diff = mus_koord.x-spm_pkt.x;
    int y_diff = mus_koord.y-(spm_pkt.y+(it+1)*sep);
    int markert = 0;
    bool inni_boks = ((x_diff >= 0) and (x_diff <= boks_breidde)) and ((y_diff >= 0) and (y_diff <= boks_høgde));
    if  (inni_boks) {
        markert = it;
        svaralt.at(markert).setButtonColorBorder(farge.bisque);
        er_kant_farget.at(it) = true;
    }
    else {
        if (er_kant_farget.at(it) == true) {
            svaralt.at(it).setButtonColorBorder(farge.white);
            er_kant_farget.at(it) = false;
        }
    }
    
}

void Skuleprove::lever() {
    close();
}

void Skuleprove::neste_side() {
    sporsmal = hent_neste_sporsmal();
    if (sporsmal.at(0) == "ferdig") {
        bla_om.setVisible(false);
        spm_boks.setText("Du har svart på alle spørjesmåla.");
        for (int i = 0; i<4; i++) {
            svaralt.at(i).setVisible(false);
        }
        add(lever_prove);
        lever_prove.setButtonColor(farge.orange_red);
        lever_prove.setButtonColorHover(farge.light_yellow);
        lever_prove.setButtonColorActive(farge.sea_green);
    }
    else {
        spm_boks.setText(sporsmal.at(0));
        for (int i = 0; i<4; i++) {
            svaralt.at(i).setLabel(sporsmal.at(i+1));
        }
    }
}

void gjer_skuleprove() {
    Skuleprove prove;
    while (!prove.should_close()) {
        for (int i = 0; i<prove.svaralt.size(); i++) {
            prove.farg_kant_om_musepeker_på(i);
        }
        prove.next_frame();
    }
    
}
