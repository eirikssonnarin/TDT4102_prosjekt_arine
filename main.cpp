#include "std_lib_facilities.h"
#include "poengsystem.h"
#include "funksjonalitet/skuleprove.h"

//------------------------------------------------------------------------------'

// C++ programs start by executing the function main
int main() {
    gjer_skuleprove<Skuleprove>();
    Poeng poeng;
    poeng.next_frame();
    poeng.wait_for(1);
    return 0;
}

//------------------------------------------------------------------------------
