#include "observasjons_test.h"



Obs_test::Obs_test(std::filesystem::path spm_fil, std::filesystem::path animasjon_fil, std::filesystem::path resultat_fil):
Skuleprove{spm_fil,resultat_fil},
spel_anim_knapp{anim_pkt,anim_størrelse+10,anim_størrelse+10,"Spel animasjon igjen"},
anim_info{animasjon_fil}
{
    //gjer klar spel_anim_knapp til å brukast seinare
    add(spel_anim_knapp);
    spel_anim_knapp.setButtonColor(farge.blanched_almond);
    spel_anim_knapp.setButtonColorHover(farge.blanched_almond);
    spel_anim_knapp.setLabelColor(farge.black);
    spel_anim_knapp.setVisible(false);
    spel_anim_knapp.setCallback(std::bind(&Obs_test::restart_anim,this));
    
    //oppdaterer medlemsvariabelen anim_info_vector med info om den første testen
    hent_ny_test();
}

void Obs_test::tolk_figur_spesifik(int fig_nr) {
    //skiljer ulike figurspesifikasjonar (t.d. tid, farge osv.) som ligg i linja inn i ein vector. Same logikk som er brukt "tidlegare" i Skuleprove::hent_neste_sporsmal()
    int forste_char_indeks = 0; //indeksen etter forrige registrerte skilje
    int registrerte_skiljer = 0;
    for (int i = 0; i<static_cast<int>(anim_info_vector.at(fig_nr).size()); i++) {
        if ((anim_info_vector.at(fig_nr)[i]) == ';') {
            figur_spesifik.push_back(anim_info_vector.at(fig_nr).substr(forste_char_indeks,i-forste_char_indeks));
            forste_char_indeks = i+1; 
            registrerte_skiljer += 1;
        } 
    }

    //sjekker om figuren skal teiknast nå eller ikkje
    double tidspkt_no = tid.stop();
    if (tidspkt_no >= 5.0) {
        spel_anim_knapp.setVisible(true);
    } 
    else if ((tidspkt_no > std::stod(figur_spesifik.at(2))) and (tidspkt_no < std::stoi(figur_spesifik.at(3)))) {
        //legg punktene som trengs for figuren inn i ein vector
        //lager n antal points utifrå dei 2n antal heiltala som ligg i posisjon-delen av figurspesifikasjonen
        fig_pkt_koord.resize(0);
        forste_char_indeks = 0; //indeksen der spørsmålet starter
        registrerte_skiljer = 0;
        for (int i = 0; i<static_cast<int>(figur_spesifik.at(4).size()); i++) {
            if ((figur_spesifik.at(4)[i]) == ',') {
                fig_pkt_koord.push_back(std::stoi(figur_spesifik.at(4).substr(forste_char_indeks,i-forste_char_indeks)));
                forste_char_indeks = i+1; 
                registrerte_skiljer += 1;
            }
        }
        fig_pkt.resize(0);
        for (int i = 0; i<static_cast<int>(fig_pkt_koord.size())/2; i++) {
            fig_pkt.push_back({anim_pkt.x + fig_pkt_koord.at(2*i),anim_pkt.y+fig_pkt_koord.at(2*i+1)});
        }
        
        //teikner sjølve figuren
        //try-catch blokken fanger det opp dersom det er feil i ein figurdefinisjon i obs_test_anim.txt fila slik at det oppstår std::out_of_range exception
        try{
        switch (static_cast<int>(string_til_figur_type.at(figur_spesifik.at(1)))) {
            case 0: //lager ein trekant
                draw_triangle(fig_pkt.at(0),fig_pkt.at(1),fig_pkt.at(2),string_til_figur_farge.at(figur_spesifik.at(0)));
                break;
            case 1: //lager ein sirkel
                draw_circle(fig_pkt.at(0),std::stoi(figur_spesifik.at(5)),string_til_figur_farge.at(figur_spesifik.at(0)));
                break;
            case 2: //lager eit kvadrat
                draw_rectangle(fig_pkt.at(0),std::stoi(figur_spesifik.at(5)),std::stoi(figur_spesifik.at(5)),string_til_figur_farge.at(figur_spesifik.at(0)));
                break;
        }
        }   
        catch(std::out_of_range& exc) {
            std::cout << "Det er feil med definisjonen i .txt-fila av figur nr. " << fig_nr + 1 << " på dette spørjesmålet. Går vidare til neste spørjesmål." << std::endl;
            valde_svaralt.push_back(0); //for å unngå feilmelding
            neste_side();
            valde_svaralt.pop_back(); //pga neste_side 
        }
    }
}

void Obs_test::restart_anim() {
    spel_anim_knapp.setVisible(false);
    tid.start();
}
