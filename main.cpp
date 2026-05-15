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
    Hospital hospital(*gui);
    hospital.LoadAllFiles();
    hospital.Login();
    gui->Destroy();
    return 0;
}