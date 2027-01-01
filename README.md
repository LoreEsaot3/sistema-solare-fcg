# Sistema Solare

Progetto di Lorenzo Baschieri, matricola S6271420.

Simulazione 2D interattiva del sistema solare (Sole, otto pianeti e Luna) e del sistema a due stelle Kepler-47, scritta in C++17 con SFML 3.0.
Distanze, dimensioni e velocità sono scelte per la leggibilità e non sono in scala.

![Simulazione completa, tappa 14](immagini/tappa14.png)

Le fasi di sviluppo sono descritte in [Relazione.md](Relazione.md).

## Requisiti

- CMake 3.22 o successivo
- Compilatore C++17
- Git e connessione di rete alla prima configurazione (SFML 3.0.0 viene scaricata automaticamente)
- Solo su Linux, le dipendenze di SFML. Su Debian/Ubuntu:

```
sudo apt install libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev \
    libgl1-mesa-dev libegl1-mesa-dev
```

## Build di tutte le tappe

Dalla cartella principale del progetto:

```
cmake -S . -B build
cmake --build build
```

## Esecuzione

Gli eseguibili vanno lanciati **da dentro la cartella `build`**, perché le risorse sono cercate in `../risorse/`.

Linux e macOS:

```
cd build
./Tappa16
```

Windows (con Visual Studio gli eseguibili sono in `build\Debug`, ma il comando va dato da `build`):

```
cd build
.\Debug\Tappa16.exe
```

Per le altre tappe basta cambiare il numero (da `Tappa01` a `Tappa16`). Nessuna richiede argomenti.

## Comandi

| Comando | Azione | Disponibile da |
|---|---|---|
| Chiusura finestra | Esce dal programma | Tappa01 |
| Spazio | Pausa / ripresa | Tappa06 |
| Freccia su / giù | Raddoppia / dimezza la velocità (dalla Tappa14 tra 0,125x e 16x) | Tappa06 |
| W, A, S, D | Sposta la vista | Tappa07 |
| Rotella del mouse | Zoom | Tappa07 |
| O | Mostra / nasconde le orbite | Tappa10 |
| T | Mostra / nasconde le scie | Tappa11 |
| B | Passa dal sistema solare a Kepler-47 e viceversa, annullando la selezione | Tappa15 |
| Click sinistro su un corpo | Lo seleziona; un click nel vuoto deseleziona | Tappa12 |

Dalla Tappa13 il corpo selezionato mostra un pannello con nome, raggio, distanza e velocità angolare.
Dalla Tappa14 Saturno ha gli anelli, selezionabili con un click come il pianeta.
Kepler-47 mostra le due stelle nella Tappa15 e anche i suoi tre pianeti dalla Tappa16.

Su macOS la lettura continua della tastiera (W, A, S, D) può richiedere l'autorizzazione in
Impostazioni di Sistema → Privacy e sicurezza → Monitoraggio input.
