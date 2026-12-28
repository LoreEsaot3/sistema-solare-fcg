#include <SFML/Graphics.hpp> 
#include <optional>

int main () {
 
    
        sf::RenderWindow window(sf::VideoMode({1000, 800}), "Sistema Solare") ; 

        sf::CircleShape sole(50.f);
        sole.setFillColor(sf::Color::Yellow); 
        sole.setPosition({500.f, 400.f});
        sole.setOrigin({50.f, 50.f});  


        while(window.isOpen()){
               while (const std:: optional event = window.pollEvent()){
                if (event->is <sf::Event::Closed>())
                    window.close();  
               }
         window.clear(sf::Color::Black); 
         window.draw(sole); 
         window.display(); 
        }

}












