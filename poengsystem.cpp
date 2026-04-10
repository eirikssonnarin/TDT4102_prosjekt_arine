#pragma once
#include "poengsystem.h"

Poeng::Poeng(std::filesystem::path fasit_og_svar_fil):
AnimationWindow{100,100,400,300," "},
hent_resultat{fasit_og_svar_fil},
poeng_sum{0},
//suksess{50},
//jukser{false},
fasit_og_svar{hent_fasit_og_svar()},
vis_poeng_res{poeng_sum_tekst()}
{
    add(vis_poeng_res);
    vis_poeng_res.setBoxColor(farge.white);
    vis_poeng_res.setTextColor(farge.black);
}

TDT4102::TextBox Poeng::poeng_sum_tekst() {
    std::string tekst = "Din poengsum er " + std::to_string(poeng_sum) + " av " + std::to_string(maks_poeng_sum);
    TDT4102::TextBox poeng_sum_tekstboks({0,0},400,300,tekst);
    //TDT4102::TextBox suksess_poeng_tekst({50,110},200,100,"   ->   ");
    return poeng_sum_tekstboks;
}

 std::array<std::string,2> Poeng::hent_fasit_og_svar() {
    std::string res_linje;
    std::getline(hent_resultat,res_linje);
    std::array<std::string,2> res_arr;
    for (int i = 0; i< static_cast<int>(res_linje.size()); i++) {  
        if (res_linje.at(i) == ';') {
            res_arr.at(0) = res_linje.substr(0,i);
            res_arr.at(1) = res_linje.substr(i+1,static_cast<int>(res_linje.size()));
        }
    }
    //definerer maksimal poengutteljing
    maks_poeng_sum = fasit_og_svar.at(0).size();
    
    //teljer opp kor mange poeng brukaren fekk
    for (int i=0; i< static_cast<int>(res_arr.at(0).size()); i++) {
        if (res_arr.at(0)[i] == res_arr.at(1)[i]) {
            poeng_sum += 1;
        }
    }
    return res_arr;
}