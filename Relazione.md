# Sistema Solare: relazione di progetto

**Studente:** Lorenzo Baschieri, matricola S6271420

## Obiettivo

Realizzare con SFML 3.0 una simulazione 2D interattiva del sistema solare: il Sole, gli otto pianeti e la Luna in moto su orbite circolari, con controllo del tempo, navigazione della vista e informazioni sui corpi selezionati. Nelle ultime due tappe si aggiunge un secondo sistema, Kepler-47, con due stelle. Non è una simulazione fisica: orbite, dimensioni e velocità sono scelte per la leggibilità.

![Simulazione completa, tappa 14](immagini/tappa14.png)

## Tappe di sviluppo

| Tappa | Cosa aggiunge o risolve |
|---|---|
| 01 | Finestra, ciclo principale, gestione della chiusura e disegno del Sole |
| 02 | Un pianeta in orbita circolare, con posizione calcolata tramite seno e coseno |
| 03 | Una Luna che orbita attorno al pianeta in movimento |
| 04 | Classe `CorpoCeleste` e `std::vector` per gli otto pianeti |
| 05 | Movimento indipendente dal frame rate tramite `sf::Clock` e `dt` |
| 06 | Pausa e variazione della velocità da tastiera |
| 07 | Spostamento e zoom della vista con `sf::View` |
| 08 | Posizioni calcolate componendo trasformazioni gerarchiche (`sf::Transform`) |
| 09 | Texture per tutti i corpi, conservate in una `std::map` |
| 10 | Disegno delle orbite, attivabile e disattivabile |
| 11 | Scie sfumate dietro pianeti e Luna |
| 12 | Selezione dei corpi con il mouse e anello di evidenziazione |
| 13 | Pannello informativo con il testo del corpo selezionato |
| 14 | Rifiniture di robustezza (limiti di velocità, angoli, `dt`, spostamento della vista) e anelli di Saturno |
| 15 | Secondo sistema con le due stelle di Kepler-47, scelto con il tasto B |
| 16 | I tre pianeti di Kepler-47, con texture tinte |

## Le fasi nel dettaglio

### Fondamenta (tappe 01–03)

La tappa 01 crea la finestra 1000×800, il ciclo principale con la gestione dell'evento di chiusura e un `sf::CircleShape` giallo per il Sole. L'origine del cerchio è spostata nel suo centro, così la posizione indicata corrisponde al centro del corpo.

La tappa 02 aggiunge un pianeta: a ogni fotogramma l'angolo aumenta e la posizione è `centro + r (cos θ, sin θ)`. Nella tappa 03 la Luna usa la stessa formula, prendendo come centro la posizione appena calcolata del pianeta.

![Tappa 03: Sole, pianeta e Luna](immagini/tappa03.png)

### Struttura del codice e tempo (tappe 04–06)

Nella tappa 04 il codice ripetuto confluisce nella classe `CorpoCeleste`, che contiene forma, angolo, distanza e velocità e offre i metodi `aggiorna` e `disegna`. Gli otto pianeti sono elementi di uno `std::vector`, quindi aggiungerne uno richiede una sola riga.

Fino a qui gli angoli avanzano di una quantità fissa a ogni fotogramma, e la velocità dipende dalla macchina. Dalla tappa 05 le velocità sono in radianti al secondo e vengono moltiplicate per `dt`, misurato con `sf::Clock`.

La tappa 06 usa questo fattore per controllare il tempo: un moltiplicatore raddoppia o dimezza `dt` e la pausa lo azzera. Il resto della simulazione non cambia.

### Vista e trasformazioni (tappe 07–08)

La tappa 07 introduce una `sf::View`, spostata con W, A, S, D e ingrandita con la rotella. La scena si muove senza modificare le coordinate dei corpi.

Nella tappa 08 le posizioni non sono più calcolate a mano. Ogni corpo parte dalla `sf::Transform` del corpo attorno a cui orbita, poi applica una rotazione e una traslazione: Sole → pianeta → Luna. La stessa trasformazione serve poi a disegnare corpo, texture, selezione e anelli.

### Aspetto (tappe 09–11)

La tappa 09 applica le texture, conservate in una `std::map` indicizzata per nome; la mappa vive per tutto il programma, perché le forme tengono solo un puntatore alla texture. Il filtro di smussatura è attivato su tutte.

La tappa 10 disegna le orbite come cerchi vuoti con 200 punti, centrati sul corpo padre: quella della Luna segue quindi la Terra.

La tappa 11 aggiunge le scie. Ogni corpo conserva in una `std::deque` le ultime 150 posizioni: si aggiunge in coda e si rimuove in testa in tempo costante. La scia è una `sf::VertexArray` di tipo `LineStrip`, sempre più trasparente verso le posizioni vecchie. In pausa non vengono aggiunti punti.

### Interazione (tappe 12–13)

Nella tappa 12 il click è convertito in coordinate della scena con `mapPixelToCoords`, così funziona anche con vista spostata o ingrandita. Viene scelto il corpo più vicino tra quelli entro il proprio raggio più un margine proporzionale allo zoom, utile per i corpi piccoli. Il corpo scelto è circondato da un anello bianco.

La tappa 13 mostra un pannello con nome, raggio, distanza e velocità. È disegnato con la vista predefinita, quindi resta fermo sullo schermo.

### Rifiniture e anelli (tappa 14)

La tappa 14 limita velocità, angoli e durata dei fotogrammi (vedi sotto) e aggiunge gli anelli di Saturno. Sono una corona circolare costruita con una `sf::VertexArray` di tipo `TriangleStrip`, formata da 128 settori, con raggio interno ed esterno pari a 1,24 e 2,27 volte quello del pianeta. La texture è una striscia che descrive l'anello dal bordo interno a quello esterno: a ogni coppia di vertici si assegnano i due estremi della striscia. Gli anelli usano la trasformazione di Saturno, e anche l'area cliccabile e l'anello di selezione li comprendono.

![Saturno selezionato, con gli anelli e il pannello](immagini/tappa14_saturno.png)

### Un sistema con due soli (tappe 15–16)

Ho aggiunto Kepler-47, un sistema reale in cui tre pianeti orbitano attorno a una coppia di stelle, per affiancare al sistema solare qualcosa di diverso.

Nella tappa 15 le due stelle girano attorno allo stesso punto vuoto, il centro di massa, con la stessa velocità e sempre ai lati opposti: la più grande su un cerchio stretto, la più piccola su uno più largo. Per farlo il costruttore di `CorpoCeleste` riceve un angolo iniziale, con valore predefinito zero: la seconda stella parte da π e le righe degli altri corpi non cambiano. Il tasto B inverte un `bool` che decide quale sistema disegnare e quali corpi sono cliccabili, e annulla la selezione. Tutti i corpi continuano a muoversi anche quando non sono visibili.

La tappa 16 aggiunge i pianeti b, d e c in un secondo `std::vector`. Le velocità rispettano i rapporti tra i periodi (circa 49, 187 e 303 giorni); raggi e distanze sono adattati per la leggibilità. La gravità non viene calcolata e le orbite sono circolari. Di questi pianeti non si conosce l'aspetto: riusano le texture di Nettuno, Giove e Urano, tinte con il nuovo metodo `setColore`, che va chiamato dopo `setTexture`.

![Kepler-47, tappa 16](immagini/tappa16_kepler.png)

## Problemi riscontrati e soluzioni

- **Crescita illimitata degli angoli.** Con esecuzioni lunghe un `float` perde precisione; dalla tappa 14 l'angolo è ridotto modulo 2π con `std::fmod`.
- **Velocità senza limiti.** Premendo ripetutamente le frecce la simulazione diventava incontrollabile; il moltiplicatore è limitato tra 0,125 e 16.
- **Salti dopo un blocco.** Un fotogramma molto lungo produceva un grande avanzamento; `dt` è limitato a 0,05 s.
- **Spostamento poco adatto allo zoom.** Il passo fisso è stato sostituito da un passo proporzionale alla larghezza della vista.
- **Percorsi delle risorse.** Sono relativi (`../risorse/`), quindi i programmi vanno lanciati dalla cartella `build`.

## Limiti noti

- Per la Luna il pannello indica come "distanza dal centro" la distanza dalla Terra.
- La Luna eredita la rotazione della Terra: la sua velocità apparente è la somma delle due (circa 3,94 rad/s), mentre il pannello riporta 3.

## Codice e risorse esterne

- **Dati su Kepler-47:** https://arxiv.org/abs/1904.07255 e https://arxiv.org/abs/1208.5489
- **SFML 3.0.0:** https://github.com/SFML/SFML
- **Texture dei corpi celesti e degli anelli:** Solar System Scope, https://www.solarsystemscope.com/textures/, licenza [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- **Font DejaVu Sans:** https://dejavu-fonts.github.io
- **Claude Code (Anthropic):** usato nella fase finale per verificare la compilazione delle tappe. Ha corretto i percorsi delle texture nella tappa 09, un nome di funzione nelle tappe 13 e 14 e un carattere spurio nella tappa 14; in `CMakeLists.txt` ha aggiunto il target della tappa 14 e l'impostazione per CMake 4. Nella tappa 14 ha scritto il codice degli anelli di Saturno (`setAnelli`, `ingombro`, il disegno degli anelli e il relativo caricamento della texture). Ha preparato gli screenshot e ha redatto il README e questa relazione.
- **Chat AI (Claude):** usata durante lo sviluppo per capire il codice da scrivere e individuare i miei errori; il codice delle tappe è stato scritto dallo studente, salvo le correzioni e il codice elencati sopra.
- **Tappe 15 e 16:** il codice è stato scritto dallo studente con l'aiuto dell'IA, come nelle altre tappe. Claude Code ha proposto il sistema Kepler-47, ne ha cercato i dati e mi ha guidato passo per passo con spiegazioni ed esempi di codice, usati in particolare per: la separazione del disegno dei due sistemi, l'annullamento della selezione con il tasto B e i corpi cliccabili (tappa 15); il disegno e i corpi cliccabili dei pianeti di Kepler, il metodo `setColore`, le loro texture e tinte (tappa 16). Ha anche aggiornato README, relazione e screenshot.
- **Presentazione:** preparata con Claude a partire dal codice e da questa relazione.
