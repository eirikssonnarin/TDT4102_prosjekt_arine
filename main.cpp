#include "std_lib_facilities.h"
#include "funksjonalitet/poengsystem.h"
#include "funksjonalitet/skuleprove.h"
#include "funksjonalitet/observasjons_test.h"

//------------------------------------------------------------------------------'

// C++ programs start by executing the function main
int main() {
    //Køyrer ein "ordinær" skuleprøve og viser poengsum etterpå
    gjer_prove<Skuleprove>();
    Poeng poeng_skuleprove("C:/GitHub/TDT4102_prosjekt_arine/info_filer/skuleprove_resultat.txt");
    poeng_skuleprove.wait_for_close();
    //Køyrer skuleprøve med animasjonar og viser poengsum etterpå
    gjer_prove<Obs_test>();
    Poeng poeng_obs_test("C:/GitHub/TDT4102_prosjekt_arine/info_filer/obs_test_res.txt");
    poeng_obs_test.wait_for_close();
    return 0;
} 

//------------------------------------------------------------------------------
