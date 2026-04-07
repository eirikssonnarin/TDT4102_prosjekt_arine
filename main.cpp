#include "std_lib_facilities.h"
#include "poengsystem.h"
#include "scenario/skuleprove.h"

//------------------------------------------------------------------------------'

// C++ programs start by executing the function main
int main() {
    //gjer_skuleprove<Skuleprove>();
    gjer_skuleprove<Skuleprove>();
    Poeng poeng;
    poeng.next_frame();
    poeng.wait_for(1);
    //AnimationWindow vindu;
    //TDT4102::Slider {{100,100},500,100,1,99,50,1};
    //vindu.add(slider);
    //vindu.wait_for_close();
    return 0;
}

//------------------------------------------------------------------------------
