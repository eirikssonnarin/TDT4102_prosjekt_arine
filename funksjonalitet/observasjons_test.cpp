#include "observasjons_test.h"



Obs_test::Obs_test(std::filesystem::path spm_fil, std::filesystem::path animasjon_fil, std::filesystem::path resultat_fil):
Skuleprove{spm_fil,resultat_fil},
spel_anim_knapp{anim_pkt,anim_størrelse,anim_størrelse,"Spel animasjon igjen"},
anim_info{animasjon_fil}
{
    hent_ny_test();
    //add(spel_anim_knapp);
}



void Obs_test::tolk_figur_spesifik(int fig_nr) {
    int forste_char_indeks = 0; //indeksen etter forrige registrerte skilje
    int registrerte_skiljer = 0;
    for (int i = 0; i<static_cast<int>(anim_info_vector.at(fig_nr).size()); i++) {
        //skiljer ulike figurspesifikasjonar (t.d. tid, farge osv.) som ligg i linja inn i ein vector. Same logikk som er brukt "tidlegare" i Skuleprove::hent_neste_sporsmal()
        if ((anim_info_vector.at(fig_nr)[i]) == ';') {
            figur_spesifik.push_back(anim_info_vector.at(fig_nr).substr(forste_char_indeks,i-forste_char_indeks));
            forste_char_indeks = i+1; 
            registrerte_skiljer += 1;
        } 
    }

    //legg punktene som trengs for figuren inn i ein vector
    //lager n antal points utifrå dei 2n antal heiltala som ligg i posisjon-delen av figurspesifikasjonen
    fig_pkt_koord.resize(0);
    forste_char_indeks = 0; //indeksen der spørsmålet starter
    registrerte_skiljer = 0;
    for (int i = 0; i<static_cast<int>(figur_spesifik.at(3).size()); i++) {
        if ((figur_spesifik.at(3)[i]) == ',') {
            fig_pkt_koord.push_back(std::stoi(figur_spesifik.at(3).substr(forste_char_indeks,i-forste_char_indeks)));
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
            draw_circle(fig_pkt.at(0),std::stoi(figur_spesifik.at(4)),string_til_figur_farge.at(figur_spesifik.at(0)));
            break;
        case 2: //lager eit kvadrat
            draw_rectangle(fig_pkt.at(0),std::stoi(figur_spesifik.at(4)),std::stoi(figur_spesifik.at(4)),string_til_figur_farge.at(figur_spesifik.at(0)));
            break;
    }
    }   
    catch(std::out_of_range& exc) {
        std::cout << "Det er feil med definisjonen i .txt-fila av figur nr. " << fig_nr + 1 << " på dette spørjesmålet. Går vidare til neste spørjesmål." << std::endl;
        valde_svaralt.push_back(0);
        neste_side();
    }
}
