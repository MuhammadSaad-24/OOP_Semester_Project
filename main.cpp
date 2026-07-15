#include"GUI.h"
#include"Hospital.h"
#include"Filehandler.h"
#include<iostream>
#include"Person.h"
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

int main()
{
    SFML_Linkage* gui = SFML_Linkage::GetInstance();
    Hospital* hospital = Hospital::Construct(*gui);
    hospital->Login();
    gui->Destroy();
    hospital->Destroy();
    return 0;
}