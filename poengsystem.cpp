#include "poengsystem.h"

Poeng::Poeng() {
    moral = 50;
    suksess = 50;
    jukser = false;
}

void Poeng::endre_moral(int endring) {
    moral += endring;
}

void Poeng::endre_suksess(int endring) {
    suksess += endring;
}