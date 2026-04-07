#include "muspresisjon_spel.h"


Obs_test::Obs_test() 
{
    Skuleprove powerup_val;
    hent_spm = std::ifstream{"./scenario_info/muspresisjon_powerup_val.txt"};
    reg_svaralt = std::ofstream{"./scenario_info/skuleprove_resultat.txt"};
}