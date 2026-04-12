#pragma once
#include "skuleprove.h"
#include <map>
#include "ikkje_til_vurdering_kode/Stopwatch.h"

//Oppretter scoped enum med figurtyper og maps med farger for å omgjere info i obs_test_anim.txt til animasjon seinare
enum class figur_type{trekant,sirkel,kvadrat};

const std::map<std::string,TDT4102::Color> string_til_figur_farge {
    {"raud",TDT4102::Color::red},
    {"grøn",TDT4102::Color::green},
    {"blaa",TDT4102::Color::blue},
    {"lilla",TDT4102::Color::purple},
    {"oransje",TDT4102::Color::orange},
    {"gul",TDT4102::Color::yellow},
    {"kvit",TDT4102::Color::white}
};
const std::map<std::string,figur_type> string_til_figur_type {
    {"trekant",figur_type::trekant},
    {"sirkel",figur_type::sirkel},
    {"kvadrat",figur_type::kvadrat},
};


class Obs_test: public Skuleprove { //Observasjonstestklasse, som arver frå Skuleprove
private:
    bool snudd;
    Stopwatch tid;
    TDT4102::Button spel_anim_knapp;
    std::vector<std::string> anim_info_vector;
    std::vector<std::string> figur_spesifik;
    std::vector<int> fig_pkt_koord;
    std::vector<TDT4102::Point> fig_pkt;
    std::ifstream anim_info; 
    
    static constexpr TDT4102::Point anim_pkt{650,200};
    static constexpr int anim_størrelse{300};

    void hent_ny_info();
    void tolk_figur_spesifik(int fig_nr);
    void restart_anim();

    virtual void hent_ny_test() override {
    tid.start();
    spel_anim_knapp.setVisible(false);
    anim_info_vector.resize(0);
    std::string figur;
    std::getline(anim_info,figur);
    while (figur != "test over") {
        anim_info_vector.push_back(figur);
        std::getline(anim_info,figur);
        if (figur == "") { //i tilfelle det manglar "test over" linje, eller den er skrive feil. prøvde først å bruke ein try-catch blokk som catcha std::bad_alloc exception, men det funka dårleg så lar heller programmet køyre med denne løysinga, og så catcher eg neste exception.
            std::cout << ".txt-fila med spørsmål mangler \"ferdig\"-linje eller .txt-fila med animasjon har for få \"test over\" linjer. Avslutter prøven nå." << std::endl;
            lever();
            break;
        }
    }
    }
    
public:
    Obs_test(std::filesystem::path spm_fil = "C:/GitHub/TDT4102_prosjekt_arine/info_filer/obs_test_spm.txt"
    , std::filesystem::path animasjon_fil = "C:/GitHub/TDT4102_prosjekt_arine/info_filer/obs_test_anim.txt"
    , std::filesystem::path resultat_fil = "C:/GitHub/TDT4102_prosjekt_arine/info_filer/obs_test_res.txt");
    
    virtual void koyr_test() override {
        if (sporsmal.at(0) != "ferdig") {
            //Teikner opp ein boks der figurane skal vere inni
            draw_line(anim_pkt,{anim_pkt.x+anim_størrelse,anim_pkt.y});
            draw_line({anim_pkt.x+anim_størrelse,anim_pkt.y},{anim_pkt.x+anim_størrelse,anim_pkt.y+anim_størrelse});
            draw_line({anim_pkt.x+anim_størrelse,anim_pkt.y+anim_størrelse},{anim_pkt.x,anim_pkt.y+anim_størrelse});
            draw_line({anim_pkt.x,anim_pkt.y+anim_størrelse},anim_pkt);
            //teikner figurane
            for (int i = 0; i<static_cast<int>(anim_info_vector.size()); i++) {
                figur_spesifik.resize(0);
                tolk_figur_spesifik(i);
            }
        }
    }
};
