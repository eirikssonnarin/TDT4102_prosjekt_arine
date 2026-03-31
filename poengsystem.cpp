#pragma once
#include "poengsystem.h"

Poeng::Poeng():
AnimationWindow{1000,100,300,200," "},
moral{50},
suksess{50},
jukser{false},
poeng_tekst{poeng_endring_tekst()}
{
    for (int i = 0; i<int(poeng_tekst.size()); i++) {  
        add(poeng_tekst.at(i));
        poeng_tekst.at(i).setBoxColor(farge.white);
        //poeng_tekst.at(i).setVisible(true);
    }
}

void Poeng::endre_moral(int endring) {
    moral += endring;
}

void Poeng::endre_suksess(int endring) {
    suksess += endring;
}

std::array<TDT4102::TextBox,2> Poeng::poeng_endring_tekst() {
    int gamal_moral = moral;
    int gamal_suksess = suksess;

    TDT4102::TextBox moral_poeng_tekst({50,10},200,100,"   ->   ");
    TDT4102::TextBox suksess_poeng_tekst({50,110},200,100,"   ->   ");
    return std::array<TDT4102::TextBox,2>{moral_poeng_tekst,suksess_poeng_tekst};
}