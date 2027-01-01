#include <SFML/Graphics.hpp> 
#include <optional>
#include <cmath> 
#include <vector>
#include <map>
#include <string>
#include <deque>
#include <cstdio>
#include <cstdint>

class CorpoCeleste{

 public: 

    CorpoCeleste(float raggio, sf::Color colore, float dist , float vel, float angoloiniziale = 0.f){
        forma.setRadius(raggio); 
        forma.setFillColor(colore); 
        forma.setOrigin({raggio,raggio}); 
        angolo = angoloiniziale; 
        distanza = dist; 
        velocita= vel; 
        orbita.setRadius(dist);
        orbita.setPointCount(200);
        orbita.setOrigin({dist, dist});
        orbita.setFillColor(sf::Color::Transparent);
        orbita.setOutlineColor(sf::Color(80, 80, 80));
        orbita.setOutlineThickness(1.f);
        anello.setRadius(raggio + 4.f);
        anello.setOrigin({raggio + 4.f, raggio + 4.f});
        anello.setFillColor(sf::Color::Transparent);
        anello.setOutlineColor(sf::Color::White);
        anello.setOutlineThickness(2.f);
    }

    void aggiorna(const sf::Transform& padre,float dt){
        padreTrasf= padre; 
        angolo = std::fmod(angolo + velocita *dt , 2.f * 3.14159265f); //angolo che si riavvolge 
        trasf = padre; 
        trasf.rotate(sf::radians(angolo));
        trasf.translate({distanza, 0.f});

        if(dt > 0.f){
            scia.push_back(trasf.transformPoint({0.f, 0.f}));
            if (scia.size() > 150)
                scia.pop_front(); 
        }
    }

    // il colore moltiplica la texture: va chiamato dopo setTexture
    void setColore(sf::Color c){
        forma.setFillColor(c);
    }

    void setTexture(const sf::Texture& tex){
      forma.setTexture(&tex);
      forma.setFillColor(sf::Color::White); 
    }
    // anelli: corona circolare fatta di triangoli; la texture va dal bordo interno a quello esterno
    void setAnelli(const sf::Texture& tex){
        textureAnelli = &tex;
        const float interno = raggio() * 1.24f;
        const float esterno = raggio() * 2.27f;
        const float larghezza = static_cast<float>(tex.getSize().x);
        const float meta = tex.getSize().y / 2.f;
        const int segmenti = 128;

        fascia.clear();
        for(int i = 0 ; i <= segmenti ; i++){
            const float a = 2.f * 3.14159265f * i / segmenti;
            const sf::Vector2f direzione(std::cos(a), std::sin(a));
            fascia.append(sf::Vertex{direzione * interno, sf::Color::White, {0.f, meta}});
            fascia.append(sf::Vertex{direzione * esterno, sf::Color::White, {larghezza, meta}});
        }
        // l'anello di selezione deve circondare anche gli anelli
        anello.setRadius(esterno + 4.f);
        anello.setOrigin({esterno + 4.f, esterno + 4.f});
    }
    float ingombro() const{
        return textureAnelli != nullptr ? raggio() * 2.27f : raggio();
    }
    void disegna (sf::RenderWindow& window){
        window.draw (forma,trasf); 
        if(textureAnelli != nullptr){
            sf::RenderStates stati;
            stati.transform = trasf;
            stati.texture = textureAnelli;
            window.draw(fascia, stati);
        }
    }
    void disegnaOrbita(sf::RenderWindow& window){
        window.draw(orbita,padreTrasf);
    }
    void disegnaScia(sf::RenderWindow& window){
        sf::VertexArray linea(sf::PrimitiveType::LineStrip);
        for(std::size_t i = 0 ; i < scia.size() ; i++){
            std::uint8_t alpha = static_cast<std::uint8_t>(255*i /scia.size()); 
            linea.append(sf::Vertex{scia[i], sf::Color(255,255,255,alpha)});
        } 
        window.draw(linea); 
    }
    float raggio() const{
        return forma.getRadius(); 
    }
    float distanzaDa(sf::Vector2f p) const{
        sf::Vector2f c = trasf.transformPoint({0.f,0.f});
        float dx = p.x - c.x; 
        float dy = p.y - c.y; 
        return std::sqrt(dx*dx + dy*dy); 
    }
    void disegnaSelezione(sf::RenderWindow& window){
        window.draw(anello,trasf);
    }
    const sf::Transform& trasformazione () const{
        return trasf; 
    }
    void setNome(const std::string& n){
        nome = n; 
    }
    std::string descrizione() const{
        char testo[200]; 
        std::snprintf(testo, sizeof(testo), "%s\nRaggio: %.0f\nDistanza dal centro: %.0f\nVelocita angolare: %.2f rad/s",
              nome.c_str(), forma.getRadius(), distanza , velocita ); 
        
        return std::string(testo); 
    }

  private: 
    sf::CircleShape forma; 
    sf::Transform trasf; 
    sf::CircleShape orbita;
    sf::Transform padreTrasf;
    std::deque<sf::Vector2f> scia; 
    sf::CircleShape anello; 
    sf::VertexArray fascia{sf::PrimitiveType::TriangleStrip};
    const sf::Texture* textureAnelli = nullptr;
    std::string nome; 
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
        CorpoCeleste kepler47A(22.f, sf::Color::Yellow, 14.f, 3.f); 
        CorpoCeleste kepler47B(9.f , sf::Color(255, 120, 60) , 40.f, 3.f, 3.14159265f); 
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

        std::vector<CorpoCeleste> pianetiKepler;

        pianetiKepler.push_back(CorpoCeleste(6.f,sf::Color(170,150,130),110.f, 0.45f)); 
        pianetiKepler.push_back(CorpoCeleste(13.f,sf::Color(230,200,120),220.f, 0.12f));
        pianetiKepler.push_back(CorpoCeleste(9.f,sf::Color::Blue, 300.f, 0.073f));

        std::map<std::string, sf::Texture> texture;

        texture["sole"]=sf::Texture("../risorse/2k_sun.jpg");
        texture["mercurio"]=sf::Texture("../risorse/2k_mercury.jpg");
        texture["venere"]=sf::Texture("../risorse/2k_venus_surface.jpg");
        texture["terra"]=sf::Texture("../risorse/2k_earth_daymap.jpg");
        texture["luna"]=sf::Texture("../risorse/2k_moon.jpg");
        texture["marte"]=sf::Texture("../risorse/2k_mars.jpg");
        texture["giove"]=sf::Texture("../risorse/2k_jupiter.jpg");
        texture["saturno"]=sf::Texture("../risorse/2k_saturn.jpg");
        texture["urano"]=sf::Texture("../risorse/2k_uranus.jpg");
        texture["nettuno"]=sf::Texture("../risorse/2k_neptune.jpg");
        texture["anelli"]=sf::Texture("../risorse/2k_saturn_ring_alpha.png");

        for (auto& coppia : texture) {
         coppia.second.setSmooth(true);
        }

        sole.setTexture(texture["sole"]); 
        luna.setTexture(texture["luna"]);
        pianeti[0].setTexture(texture["mercurio"]);
        pianeti[1].setTexture(texture["venere"]);
        pianeti[2].setTexture(texture["terra"]);
        pianeti[3].setTexture(texture["marte"]);
        pianeti[4].setTexture(texture["giove"]);
        pianeti[5].setTexture(texture["saturno"]);
        pianeti[6].setTexture(texture["urano"]);
        pianeti[7].setTexture(texture["nettuno"]);
        pianeti[5].setAnelli(texture["anelli"]);

        kepler47A.setTexture(texture["sole"]);
        kepler47B.setTexture(texture["sole"]);
        pianetiKepler[0].setTexture(texture["nettuno"]);
        pianetiKepler[1].setTexture(texture["giove"]);
        pianetiKepler[2].setTexture(texture["urano"]);

        // aspetto di fantasia: di questi pianeti non si conosce il colore
        kepler47B.setColore(sf::Color(255, 120, 60));
        pianetiKepler[0].setColore(sf::Color(255, 170, 130));
        pianetiKepler[1].setColore(sf::Color(200, 160, 255));
        pianetiKepler[2].setColore(sf::Color(150, 255, 190));

        sole.setNome("Sole"); 
        luna.setNome("Luna");
        pianeti[0].setNome("Mercurio");
        pianeti[1].setNome("Venere");
        pianeti[2].setNome("Terra");
        pianeti[3].setNome("Marte");
        pianeti[4].setNome("Giove");
        pianeti[5].setNome("Saturno");
        pianeti[6].setNome("Urano");
        pianeti[7].setNome("Nettuno");

        kepler47A.setNome("Kepler-47 A");
        kepler47B.setNome("Kepler-47 B");
        pianetiKepler[0].setNome("Kepler-47 b");
        pianetiKepler[1].setNome("Kepler-47 d");
        pianetiKepler[2].setNome("Kepler-47 c");

        sf::Font font("../risorse/DejaVuSans.ttf");
        sf::Text testo(font, "" , 16);
        testo.setFillColor(sf::Color::White);
        testo.setPosition({20.f, 16.f});
        sf::RectangleShape pannello ({330.f,100.f});   
        pannello.setPosition({10.f,10.f}); 
        pannello.setFillColor(sf::Color(0,0,0,170)); 
        pannello.setOutlineColor(sf::Color(120,120,120)); 
        pannello.setOutlineThickness(1.f); 

        sf::Clock orologio; 
        CorpoCeleste* selezionato = nullptr; 
        bool mostraScie = true; 
        bool mostraOrbite = true;
        bool binario = false;  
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
                    if(tasto->code == sf::Keyboard::Key::Up && moltiplicatore < 16.f)    //bug per il tetto alla velcocità 
                        moltiplicatore = moltiplicatore *2.f;
                    if(tasto->code == sf::Keyboard::Key::Down && moltiplicatore > 0.125f)
                        moltiplicatore = moltiplicatore /2.f;  
                    if(tasto->code == sf::Keyboard::Key::O)
                        mostraOrbite = !mostraOrbite;
                    if(tasto->code == sf::Keyboard::Key::T) 
                        mostraScie = !mostraScie;
                    if(tasto->code == sf::Keyboard::Key::B){
                        binario = !binario;
                        selezionato = nullptr;
                    }
                }
                if (const auto* click = event ->getIf<sf::Event::MouseButtonPressed>()){
                       if(click -> button == sf::Mouse::Button::Left){
                         sf::Vector2f punto = window.mapPixelToCoords(click-> position, vista); 
                         float margine = 6.f * vista.getSize().x / 1000.f; 

                         std::vector<CorpoCeleste*> tutti; 
                         if (binario) {
                             tutti.push_back(&kepler47A);
                             tutti.push_back(&kepler47B);
                             for (CorpoCeleste& p : pianetiKepler)
                                 tutti.push_back(&p);
                         } else {
                             tutti.push_back(&sole);
                             tutti.push_back(&luna);
                             for (CorpoCeleste& p : pianeti)
                                 tutti.push_back(&p);
                         } 

                        selezionato = nullptr;
                        float migliore = 1000000.f; 
                        for (CorpoCeleste * c : tutti){
                            float d = c-> distanzaDa(punto); 
                             if ( d <= c -> ingombro () + margine && d < migliore ){
                                 migliore = d; 
                                 selezionato = c; 
                             }
                        }
                    }
                }
                if(const auto* rotella = event ->getIf<sf::Event::MouseWheelScrolled>()){
                    if (rotella -> delta >0)
                         vista.zoom(0.9f);
                    else 
                      vista.zoom(1.1f);  
                }
            }
            float passo = vista.getSize().x * 0.4f * dt;  // spostamento proporzionale allo zoom 

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                vista.move({passo,0.f});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                vista.move({0.f, -passo});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                vista.move({-passo,0.f}); 

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                vista.move({0.f,passo}); 


            if (dt > 0.05f)
                dt = 0.05f;

            dt = dt* moltiplicatore; 

                if(pausa)
                     dt= 0 ; 

            sf::Transform base; 
            base.translate(centro); 
            sole.aggiorna(base, dt); 
            kepler47A.aggiorna(base, dt);
            kepler47B.aggiorna(base , dt); 
            for (CorpoCeleste& p : pianetiKepler){
                p.aggiorna(base, dt); 
            }
            for (CorpoCeleste& p : pianeti){
                p.aggiorna(sole.trasformazione(), dt); 
            }
            luna.aggiorna(pianeti[2].trasformazione(),dt); 

        window.clear(sf::Color::Black); 
        window.setView(vista);  

            if (binario){
                for (CorpoCeleste& p : pianetiKepler) {
                    if (mostraOrbite)
                        p.disegnaOrbita(window);
                    if (mostraScie)
                        p.disegnaScia(window);
                    p.disegna(window);
                }
                kepler47A.disegna(window);
                kepler47B.disegna(window);
            } else {
                if (mostraOrbite) {
                    for (CorpoCeleste& p : pianeti)
                        p.disegnaOrbita(window);
                    luna.disegnaOrbita(window);
                }
                if (mostraScie) {
                    for (CorpoCeleste& p : pianeti)
                        p.disegnaScia(window);
                    luna.disegnaScia(window);
                }
                for (CorpoCeleste& p : pianeti)
                    p.disegna(window);
                sole.disegna(window);
                luna.disegna(window);
            }
            if (selezionato != nullptr) 
                 selezionato->disegnaSelezione(window); 
            
            if (selezionato != nullptr){
                testo.setString(selezionato->descrizione());
                window.setView(window.getDefaultView()); 
                window.draw(pannello); 
                window.draw(testo);  
            }
        window.display(); 
  }

}