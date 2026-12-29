#include <SFML/Graphics.hpp> 
#include <optional>
#include <cmath> 

int main () {
 
    
        sf::RenderWindow window(sf::VideoMode({1000, 800}), "Sistema Solare") ; 
        window.setFramerateLimit(60); 

        sf::CircleShape sole(50.f);
        sf::CircleShape pianeta(15.f); 
        sole.setFillColor(sf::Color::Yellow); 
        sole.setPosition({500.f, 400.f});
        sole.setOrigin({50.f, 50.f});  
        pianeta.setFillColor(sf::Color::Blue); 
        pianeta.setOrigin({15.f,15.f}); 
        pianeta.setPosition({700.f, 400.f}); 

        float angolo = 0.f; 
        while(window.isOpen()){
               while (const std:: optional event = window.pollEvent()){
                if (event->is <sf::Event::Closed>())
                    window.close();  
               }

        angolo = angolo + 0.01f; 
        float x = 500.f + 200.f*std::cos(angolo);
        float y = 400.f + 200.f*std::sin(angolo);

        pianeta.setPosition({x,y}); 

         window.clear(sf::Color::Black); 
         window.draw(sole); 
         window.draw(pianeta);
         window.display(); 
        }

}