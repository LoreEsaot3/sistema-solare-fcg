# Sistema Solare: relazione di progetto

## Obiettivo

Realizzare con SFML 3.0 una simulazione 2D interattiva del sistema solare: il Sole, gli otto pianeti e la Luna in moto su orbite circolari, con controllo del tempo, navigazione della vista e informazioni sui corpi selezionati. Non è una simulazione fisica: orbite, dimensioni e velocità sono scelte per la leggibilità.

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
| 14 | Rifiniture di robustezza: limiti di velocità, angoli, `dt` e spostamento della vista |

## Soluzioni tecniche

**Indipendenza dal frame rate.** Fino alla tappa 04 gli angoli avanzano di una quantità fissa a ogni fotogramma, quindi la velocità dipende dalla macchina. Dalla 05 le velocità sono in radianti al secondo e vengono moltiplicate per il tempo trascorso.

**Trasformazioni gerarchiche.** Dalla tappa 08 ogni corpo parte dalla trasformazione del corpo attorno a cui orbita, poi applica rotazione e traslazione: Sole → pianeta → Luna. Non serve più calcolare a mano le coordinate. La stessa trasformazione è usata per disegnare il corpo, la texture e l'anello di selezione.

**Scie.** Ogni corpo conserva in una `std::deque` le ultime 150 posizioni: si aggiunge in coda e si rimuove in testa in tempo costante. La scia è una `sf::VertexArray` di tipo `LineStrip` con trasparenza crescente verso le posizioni più vecchie. In pausa non vengono aggiunti punti.

**Selezione.** La posizione del click è convertita in coordinate del mondo con `mapPixelToCoords`, così funziona anche con vista spostata o zoomata. Viene scelto il corpo più vicino entro il suo raggio più un margine proporzionale allo zoom, utile per i corpi piccoli.

**Pannello informativo.** È disegnato con la vista predefinita, quindi resta fermo sullo schermo qualunque sia la vista della scena.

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

- **SFML 3.0.0:** https://github.com/SFML/SFML
- **Texture dei corpi celesti:** Solar System Scope, https://www.solarsystemscope.com/textures/, licenza [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- **Font DejaVu Sans:** https://dejavu-fonts.github.io
- **Claude Code (Anthropic):** usato nella fase finale per verificare la compilazione delle tappe. Ha corretto i percorsi delle texture nella tappa 09, un nome di funzione nelle tappe 13 e 14 e un carattere spurio nella tappa 14; in `CMakeLists.txt` ha aggiunto il target della tappa 14 e l'impostazione per CMake 4. Ha redatto il README e questa relazione.
- **Chat AI (Claude):** usata durante lo sviluppo per spiegazioni e suggerimenti; il codice delle tappe è stato scritto dallo studente, salvo le correzioni elencate sopra.
