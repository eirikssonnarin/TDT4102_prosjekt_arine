#include "std_lib_facilities.h"
#include "poengsystem.h"
#include "scenario.h"

//------------------------------------------------------------------------------'

// C++ programs start by executing the function main
int main() {
    Skuleprove prove;
    prove.wait_for_close();
    std::cout << prove.hent_neste_sporsmal().at(0) << std::endl;
    return 0;
}

//------------------------------------------------------------------------------
