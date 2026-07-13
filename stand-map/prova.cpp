//---------------------------------------- espilon = 0 ------------------------------------------------

// NTOT = 10000, num_orbite = 19, togliere orbite specifiche

//---------------------------------------- espilon = 0.1 ----------------------------------------------

// NTOT = 10000, num_orbite = 500, togliere orbite specifiche

//---------------------------------------- espilon = 0.5 ----------------------------------------------

// NTOT = 1000, num_orbite = 50, orbite specifiche per isole di stabilità

//---------------------------------------- epsilon = 1 ------------------------------------------------

// NTOT = 1000, num_orbite = 50, orbite specifiche per isole di stabilità


#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

// Funzione per mantenere i valori (x, y) all'interno del quadrato unitario [0, 1)
double wrap(double val) {
    while (val >= 1.0) val -= 1.0;
    while (val < 0.0) val += 1.0;
    return val;
}

// Funzione dedicata per calcolare e salvare una singola orbita
// Questo ci evita di riscrivere il ciclo 'for' decine di volte!
void calcola_e_salva_orbita(double x, double y, double eps, int ntot, std::ofstream& outFile) {
    // Salviamo il punto iniziale (opzionale, ma utile per avere l'orbita completa)
    outFile << x << "\t" << y << "\n";

    for (int j = 0; j < ntot; j++) {
        y = y + eps * std::sin(2.0 * 3.141 * x);
        x = x + y;

        // Riporta x e y nel range [0, 1)
        y = wrap(y);
        x = wrap(x);

        outFile << x << "\t" << y << "\n";
    }
    
    // Linee vuote per separare le orbite (utile per software di plotting come Gnuplot)
    outFile << "\n\n"; 
}

int main() {
    // --- PARAMETRI GENERALI ---
    const double EPS = 0.0;          
    const int NTOT = 1000;             

    std::ofstream outFile("stdmap.dat");
    if (!outFile) {
        std::cerr << "Errore: impossibile creare il file di output 'stdmap.dat'." << std::endl;
        return 1;
    }

    // --- 1. GENERAZIONE DELLE 50 ORBITE DI BASE ---
    int num_orbite = 19;    
    double x_0 = 0.4;    
    double y_0 = -0.0272;  
    double passo_y = std::sqrt(0.1);

    for (int i = 0; i < num_orbite; i++) {
        calcola_e_salva_orbita(x_0, y_0, EPS, NTOT, outFile);
        y_0 += passo_y; // Incrementa y_0 per la prossima iterazione
    }

    // --- 2. GENERAZIONE DELLE ORBITE SPECIFICHE (ISOLE/PUNTI EXTRA) ---
    // Invece di scrivere 5 blocchi di codice, mettiamo i punti in una lista
    struct Punto { double x, y; };
    std::vector<Punto> punti_extra = {
        {0.750, 0.4967},
        {0.31,  0.77},
        {0.35,  0.77},
        {0.28,  0.77},
        {0.29,  0.73},
        {0.7523, 0.4895}
    };

    // Cicliamo su ogni punto nella nostra lista e calcoliamo l'orbita
    for (const auto& punto : punti_extra) {
        calcola_e_salva_orbita(punto.x, punto.y, EPS, NTOT, outFile);
    }
    
    std::cout << "Simulazione completata. Dati salvati in 'stdmap.dat'." << std::endl;

    return 0;
}