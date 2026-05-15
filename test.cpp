// #include<iostream>
// #include <SFML/Graphics.hpp>
// using namespace sf;
// using namespace std;

// void SFML(Text& text,const string& SetString,const float& PositionX,const float& PositionY,Font& font,const int& FontSize,const Color& col)//for setting string
// {
//     text.setFont(font);
//     text.setString(SetString);
//     text.setCharacterSize(FontSize);
//     text.setFillColor(col);
//     text.setPosition(PositionX,PositionY);
// }

// int main() 
// {
//     string Speacialization;
//     string userInput;
//     RenderWindow window
//     (
//         VideoMode(2500, 1000),
//         "Hospital Managment System!"
//     );

//     Font font;
    
//     if(!font.loadFromFile("DejaVuSans.ttf"))
//     {
//         cout << "Font File Not Found! " << endl;
//         return -1;
//     }

//     Text heading;
//     Text label;
//     Text InputText;

//     SFML(heading,"Booking Appointment for Patient Mr. Potter",600.f,10.f,font,30,Color::Blue);
//     SFML(label,"Enter Doctor's Specialization : ",10,75,font,20,Color::Cyan);
//     SFML(InputText,"",325,75,font,20,Color::Black);

//     while (window.isOpen()) 
//     {
//         Event event;
//         while (window.pollEvent(event)) 
//         {
//             if (event.type == Event::Closed)
//                 window.close();
            
//             if (event.type == Event::TextEntered)
//             {
//                 if (event.text.unicode == 8)
//                 {
//                     if (!Speacialization.empty())//if back space entered
//                         Speacialization.pop_back();
                    
//                 }
//                 else if (event.text.unicode == 13)//if Enter pressed
//                 {
                    
//                 }
//                 else if(event.text.unicode < 128)
//                 {
//                     Speacialization += static_cast<char>(event.text.unicode);
//                 }
//             }
//         }
    
//         window.clear(Color::White);
//         InputText.setString(Speacialization + '|');
//         window.draw(heading);
//         window.draw(label);
//         window.draw(InputText);
//         window.display();
//     }
// }
