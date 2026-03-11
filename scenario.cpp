#include "scenario.h"

Skuleprove::Skuleprove():
    AnimationWindow(), //bruker standarkonstruktøren til AnimationWindow
    sporsmal_nr(0),
    spm_sti("./scenario_info/skuleprove_spm"),
    hent_spm(spm_sti),
    sporsmal{hent_neste_sporsmal()},
    sporsmal_tekst{spm_tekst_pkt,boks_breidde,boks_høgde,sporsmal.at(0)}
{
    add(sporsmal_tekst);
    std::string spm_linje;
    std::getline(hent_spm,spm_linje);
    std::cout << spm_linje << std::endl;
}

std::array<std::string,5> Skuleprove::hent_neste_sporsmal() {
    std::array<std::string,5> spm;
    std::string spm_linje;
    std::getline(hent_spm,spm_linje);
    int forrige_skilje = 0;
    int registrerte_skiljer = 0;
    for (int i=0; i<spm_linje.size(); i++) {
        if ((spm_linje[i]) == *";") {
            spm.at(registrerte_skiljer) = spm_linje.substr(forrige_skilje+1,i-forrige_skilje-1);
            forrige_skilje = i; 
            registrerte_skiljer += 1;
        }
    }
    std::cout << spm.at(0) << std::endl;
    return spm;
}

