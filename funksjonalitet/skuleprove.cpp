#include "skuleprove.h"

Skuleprove::Skuleprove(std::filesystem::path spm_sti, std::filesystem::path reg_sti):
    AnimationWindow{}, //bruker standarkonstruktøren til AnimationWindow
    spm_nr{0},
    svaralt_pkt{spm_pkt},
    lever_prove{lever_pkt,boks_breidde,boks_høgde,"Lever prøve"},
    bla_om{{700,600},200,50,"neste spørjesmål"},
    hent_spm{spm_sti},
    reg_svaralt{reg_sti},
    er_kant_farget{false,false,false,false},
    sporsmal{hent_neste_sporsmal()},
    spm_boks{spm_pkt,boks_breidde,boks_høgde,sporsmal.at(0)},//static_cast<std::string>(sporsmal.at(0))},
    svaralt{lag_svaraltknappar()}
{   
    //this->spm_boks.setText(sporsmal.at(0)); //Workaround, sidan programmet ikkje ville la me setje inn teksten sporsmal.at(0) direkte i initialiseringslista for some reason.
    valde_svaralt.push_back(0);
    
    //legg inn tekstboks og knappar initialisert over
    add(bla_om);
    add(spm_boks);
    spm_boks.setBorderColor(farge.white_smoke);
    spm_boks.setBoxColor(farge.white_smoke);
    spm_boks.setTextColor(farge.black);
    for (int i = 0; i<4; i++) {
        add(svaralt.at(i));
        svaralt.at(i).setCallback(std::bind(Skuleprove::reg_vald_svaralt,this));
        svaralt.at(i).setButtonColor(farge.white_smoke);
        svaralt.at(i).setButtonColorBorder(farge.black);
        svaralt.at(i).setButtonColorHover(farge.white_smoke);
        svaralt.at(i).setButtonColorActive(farge.white_smoke);
        svaralt.at(i).setLabelColor(farge.black);
    //add(lever_prove);
    //lever_prove.setVisible(false);

    //gir resten av knappane funksjonalitet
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

    //henter fasit på riktig alternativ (int som ligg heilt først på linja i .txt-fil)
    //std::cout << static_cast<int>((spm_linje.at(0)))-static_cast<int>('0') << std::endl;
    reg_svaralt << static_cast<int>((spm_linje.at(0)))-static_cast<int>('0');

    //henter spørsmål og svaralternativ
    int forste_char_indeks = 2; //indeksen der spørsmålet starter
    int registrerte_skiljer = 0;
    for (int i = 2; i < static_cast<int>(spm_linje.size()); i++) {
        if ((spm_linje[i]) == ';') {
            spm.at(registrerte_skiljer) = spm_linje.substr(forste_char_indeks,i-forste_char_indeks);
            forste_char_indeks = i+1; 
            registrerte_skiljer += 1;
        }
    }

    hent_ny_test(); //Kun relevant for Klasser som arver frå Skuleprove, der funksjonen er definert.
    return spm;
}

//sjølvforklarande, lagar knappar med viss avstand sep imellom. Svaralternativa ligg lagra i sporsmal-array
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

void Skuleprove::farg_kant_om_musepeker_paa(int it) {
    TDT4102::Point mus_koord = get_mouse_coordinates();
    int x_diff = mus_koord.x-spm_pkt.x;
    int y_diff = mus_koord.y-(spm_pkt.y+(it+1)*sep);
    int markert = 0;
    bool inni_boks = ((x_diff >= 0) and (x_diff <= boks_breidde)) and ((y_diff >= 0) and (y_diff <= boks_høgde));
    //sjekker om musepekeren er på ein boks, og farger i så fall kanten på boksen
    if  (inni_boks) {
        markert = it;
        svaralt.at(markert).setButtonColorBorder(farge.yellow_green);
        er_kant_farget.at(it) = true;
    }
    else {
        if (er_kant_farget.at(it) == true) {
            svaralt.at(it).setButtonColorBorder(farge.black);
            er_kant_farget.at(it) = false;
        }
    }
}

void Skuleprove::lever() {
    reg_svaralt << ';';
    for (int i = 0; i<static_cast<int>(valde_svaralt.size()); i++) {
        reg_svaralt <<  valde_svaralt.at(i);
    }
    close();
}

void Skuleprove::neste_side() {
    if (valde_svaralt.at(spm_nr) != 0) {
        svaralt.at(valde_svaralt.at(spm_nr)-1).setButtonColor(farge.white);
        svaralt.at(valde_svaralt.at(spm_nr)-1).setButtonColorHover(farge.white);
    }
    spm_nr += 1;
    try {
    sporsmal = hent_neste_sporsmal();
    } 
    catch (std::out_of_range& exc) {
    std::cout << ".txt-fila med spørjesmål har ein tom linje, eller mangler ein linje der det kun står ferdig for å fortelje programmet at testen er over. Avslutter prøven nå." << std::endl;
    lever();
    }
    if (sporsmal.at(0) == "ferdig") {
        //set opp siste sida
        bla_om.setVisible(false);
        spm_boks.setText("Du har svart på alle spørjesmåla.");
        spm_boks.setBoxColor(farge.white_smoke);
        spm_boks.setBorderColor(farge.white_smoke);
        for (int i = 0; i<4; i++) {
            svaralt.at(i).setVisible(false);
        }
        add(lever_prove);
        lever_prove.setButtonColor(farge.orange_red);
        lever_prove.setButtonColorHover(farge.light_yellow);
        lever_prove.setButtonColorActive(farge.sea_green);
    }  
    else {
        valde_svaralt.push_back(0); //vald svaralternativ 0 tyder at bruker ikkje har vald eit alternativ.
        spm_boks.setText(sporsmal.at(0));
        for (int i = 0; i<4; i++) {
            svaralt.at(i).setLabel(sporsmal.at(i+1));
            //gjer knappar "usynlege" der svaralternativet mangler:
            if (sporsmal.at(i+1) == "") {
                svaralt.at(i).setVisible(false);
            }
            else {
                svaralt.at(i).setVisible(true); //passer på så alle svaralternativ som skal vere synlege er synlege
            }
        }
    }
}

void Skuleprove::reg_vald_svaralt() {
    //sjekker kva boks musa er i idet knappen trykkes på og registrerer svaralternativ-nummeret
    //inn i valde_svaralt-vectoren på indeksen som korresponderer med spørsmålnummeret.
    if (valde_svaralt.at(spm_nr) != 0) {
        svaralt.at(valde_svaralt.at(spm_nr)-1).setButtonColor(farge.white_smoke);
        svaralt.at(valde_svaralt.at(spm_nr)-1).setButtonColorHover(farge.white_smoke);
    }
    if (get_mouse_coordinates().y >= (spm_pkt.y + 2*sep)) {
        if (get_mouse_coordinates().y >= (spm_pkt.y + 3*sep)) {
            if (get_mouse_coordinates().y >= (spm_pkt.y + 4*sep)) {
                valde_svaralt.at(spm_nr) = 4;
            }
            else {
                valde_svaralt.at(spm_nr) = 3;
            } 
        }
        else {
            valde_svaralt.at(spm_nr) = 2;
        }
    }
    else {
        valde_svaralt.at(spm_nr) = 1;
    }
    svaralt.at(valde_svaralt.at(spm_nr)-1).setButtonColor(farge.turquoise);
    svaralt.at(valde_svaralt.at(spm_nr)-1).setButtonColorHover(farge.turquoise);

}

