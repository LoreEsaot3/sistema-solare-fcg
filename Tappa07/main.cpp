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

    void aggiorna(sf::Vector2f centro,float dt){
        angolo = angolo + velocita *dt;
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
        CorpoCeleste luna (2.f, sf::Color(180,180,180), 14.f, 3.f); 

        std::vector<CorpoCeleste> pianeti; 
        pianeti.push_back(CorpoCeleste(4.f,sf::Color(170,150,130),50.f, 1.92f)); //Mercurio 
        pianeti.push_back(CorpoCeleste(7.f,sf::Color(230,200,120),72.f, 1.2f)); //Venere
        pianeti.push_back(CorpoCeleste(8.f,sf::Color::Blue, 102.f, 0.942f)); //Terra 
        pianeti.push_back(CorpoCeleste(5.f,sf::Color::Red, 132.f, 0.684f)); //Marte  
        pianeti.push_back(CorpoCeleste(18.f,sf::Color(210,160,110), 175.f,0.276f)); //Giove
        pianeti.push_back(CorpoCeleste(15.f, sf::Color(225,200,140),230.f,0.174f)); //Sauturno 
        pianeti.push_back(CorpoCeleste(11.f, sf::Color(150,220,230),280.f, 0.102f)); //Urano
        pianeti.push_back(CorpoCeleste(11.f, sf::Color(70,100,230),330.f,0.072f)); //Nettuno

        sf::Clock orologio; 
        bool pausa = false; 
        float moltiplicatore = 1.f; 
        sf::View vista = window.getDefaultView(); 

            while(window.isOpen()){
                float dt = orologio.restart().asSeconds();
                while (const std:: optional event = window.pollEvent()){
                    if (event->is <sf::Event::Closed>())
                        window.close();  
                if(const auto* tasto= event->getIf<sf::Event::KeyPressed>()){
                    if(tasto->code == sf::Keyboard::Key::Space)
                        pausa = !pausa; 
                    if(tasto->code == sf::Keyboard::Key::Up) 
                        moltiplicatore = moltiplicatore *2.f;
                    if(tasto->code == sf::Keyboard::Key::Down)
                        moltiplicatore = moltiplicatore /2.f;  
                }
                if(const auto* rotella = event ->getIf<sf::Event::MouseWheelScrolled>()){
                    if (rotella -> delta >0)
                         vista.zoom(0.9f);
                    else 
                      vista.zoom(1.1f);  
                }
            }
            float passo = 400.f* dt; 

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                vista.move({passo,0.f});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                vista.move({0.f, -passo});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                vista.move({-passo,0.f}); 

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                vista.move({0.f,passo}); 

            dt = dt*moltiplicatore; 

                if(pausa)
                     dt= 0 ; 

            sole.aggiorna(centro,dt); 
             for(CorpoCeleste& p : pianeti){
                p.aggiorna(sole.posizione(),dt); 
             }
             luna.aggiorna(pianeti[2].posizione(),dt); 

        window.clear(sf::Color::Black); 
        window.setView(vista);     
            for (CorpoCeleste& p : pianeti){
                p.disegna(window);
            }
            
            sole.disegna(window); 
            luna.disegna(window); 
        window.display(); 
  }

}