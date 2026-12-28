#include <SFML/Graphics.hpp> 
#include <optional>
#include <cmath> 
#include <vector>

class CorpoCeleste{

 public: 

    CorpoCeleste(float raggio, sf::Color colore, float dist , float vel){
        forma.setRadius(raggio); 
        forma.setFillColor(colore); 
        forma.setOrigin({raggio,raggio}); 
        angolo = 0.f; 
        distanza = dist; 
        velocita= vel; 
    }

    void aggiorna(sf::Vector2f centro){
        angolo = angolo + velocita;
        float x = centro.x + distanza*std::cos(angolo); 
        float y = centro.y + distanza*std::sin(angolo); 
        forma.setPosition({x,y}); 
    }
    void disegna (sf::RenderWindow& window){
        window.draw (forma); 
    }
    sf::Vector2f posizione() const{
        return forma.getPosition(); 
    }

  private: 
    sf::CircleShape forma; 
    float angolo; 
    float distanza; 
    float velocita; 
};

int main () {
 
    //Ordine pianeti inseriti nel Vector = pianeti[Mercurio, Venere, Terra , Marte , Giove , Saturno , Urano, Nettuno]
        sf::RenderWindow window(sf::VideoMode({1000, 800}), "Sistema Solare") ; 
        window.setFramerateLimit(60); 

        sf::Vector2f centro ({500.f,400.f});
         
        CorpoCeleste sole (30.f, sf::Color::Yellow, 0.f, 0.f); 
        CorpoCeleste luna (2.f, sf::Color(180,180,180), 14.f, 0.05f); 

        std::vector<CorpoCeleste> pianeti; 
        pianeti.push_back(CorpoCeleste(4.f,sf::Color(170,150,130),50.f, 0.032f)); //Mercurio 
        pianeti.push_back(CorpoCeleste(7.f,sf::Color(230,200,120),72.f, 0.020f)); //Venere
        pianeti.push_back(CorpoCeleste(8.f,sf::Color::Blue, 102.f, 0.0157f)); //Terra 
        pianeti.push_back(CorpoCeleste(5.f,sf::Color::Red, 132.f, 0.0114f)); //Marte  
        pianeti.push_back(CorpoCeleste(18.f,sf::Color(210,160,110), 175.f,0.0046f)); //Giove
        pianeti.push_back(CorpoCeleste(15.f, sf::Color(225,200,140),230.f,0.0029f)); //Sauturno 
        pianeti.push_back(CorpoCeleste(11.f, sf::Color(150,220,230),280.f, 0.0017f)); //Urano
        pianeti.push_back(CorpoCeleste(11.f, sf::Color(70,100,230),330.f,0.0012f)); //Nettuno

            while(window.isOpen()){
                while (const std:: optional event = window.pollEvent()){
                    if (event->is <sf::Event::Closed>())
                        window.close();  
                }

            sole.aggiorna(centro); 
             for(CorpoCeleste& p : pianeti){
                p.aggiorna(sole.posizione()); 
             }
             luna.aggiorna(pianeti[2].posizione()); 

        window.clear(sf::Color::Black); 
            
            for (CorpoCeleste& p : pianeti){
                p.disegna(window);
            }
            
            sole.disegna(window); 
            luna.disegna(window); 
        window.display(); 
  }

}