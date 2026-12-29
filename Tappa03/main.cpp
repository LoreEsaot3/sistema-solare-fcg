#include <SFML/Graphics.hpp> 
#include <optional>
#include <cmath> 

int main () {
 
    
        sf::RenderWindow window(sf::VideoMode({1000, 800}), "Sistema Solare") ; 
        window.setFramerateLimit(60); 

        sf::CircleShape sole(50.f);
        sf::CircleShape pianeta(15.f); 
        sf::CircleShape luna(5.f); 
        sole.setFillColor(sf::Color::Yellow); 
        sole.setPosition({500.f, 400.f});
        sole.setOrigin({50.f, 50.f});  
        pianeta.setFillColor(sf::Color::Blue); 
        pianeta.setOrigin({15.f,15.f}); 
        pianeta.setPosition({700.f, 400.f}); 
        luna.setFillColor(sf::Color(180,180,180));  
        luna.setOrigin({5.f,5.f}); 

        float angolo = 0.f; 
        float angololuna = 0.f; 
           while(window.isOpen()){
               while (const std:: optional event = window.pollEvent()){
                if (event->is <sf::Event::Closed>())
                    window.close();  
               }

          angolo = angolo + 0.01f; 
          float x = 500.f + 200.f*std::cos(angolo);
          float y = 400.f + 200.f*std::sin(angolo);

            pianeta.setPosition({x,y}); 
       
          angololuna = angololuna + 0.05f; 
          float LunaX = x + 40.f*std::cos(angololuna); 
          float LunaY = y + 40.f*std::sin(angololuna); 

           luna.setPosition({LunaX,LunaY}); 

    window.clear(sf::Color::Black); 
    window.draw(sole); 
    window.draw(pianeta);
    window.draw(luna);
    window.display(); 
  }

}