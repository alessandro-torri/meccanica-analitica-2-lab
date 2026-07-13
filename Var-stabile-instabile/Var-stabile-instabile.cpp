#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>

constexpr int ITER = 9;
constexpr int NUM = 1000;
constexpr double EPS = 0.2;

// Rientra nel quadrato
double Modulo(double x) {
    while (x > 1.0) x -= 1.0;
    while (x < 0.0) x += 1.0;
    if (x > 0.5) x -= 1.0;
    return x;
}

// Calcolo dell'orbita
void Orbita(double x0, double y0, std::ofstream& S) {
    S << x0 << " " << y0 << "\n";
    
    for (int i = 0; i < ITER; i++) {
        double x1 = x0 + EPS * std::sin(2 * M_PI * y0);
        double y1 = y0 + x1;
        
        x1 = Modulo(x1);
        y1 = Modulo(y1);
        
        S << x1 << " " << y1 << "\n";
        x0 = x1;
        y0 = y1;
    }
    S << "0.5 0.5\n-0.5 -0.5\n\n\n";
}

// Calcolo dell'orbita inversa
void OrbitaInst(double x0, double y0, std::ofstream& S1) {
    S1 << x0 << " " << y0 << "\n";
    
    for (int i = 0; i < ITER; i++) {
        double y1 = y0 - x0;
        double x1 = x0 - EPS * std::sin(2 * M_PI * (y0 - x0));
        
        x1 = Modulo(x1);
        y1 = Modulo(y1);
        
        S1 << x1 << " " << y1 << "\n";
        x0 = x1;
        y0 = y1;
    }
    S1 << "0.5 0.5\n-0.5 -0.5\n";
}

int main() {
    std::ofstream S("orbita.dat");
    std::ofstream S1("orbita2.dat");

    // Controllo che i file siano stati aperti correttamente
    if (!S.is_open() || !S1.is_open()) {
        std::cerr << "Errore durante l'apertura dei file di output." << std::endl;
        return 1;
    }

    double x0_val = -0.01; 
    double x1_val = 0.01;

    for (int i = 0; i < NUM; i++) {
        double x = i * (x1_val - x0_val) / NUM + x0_val;
        double gamma = 0.5 * (2 + EPS * 2 * M_PI + std::sqrt(4 * M_PI * M_PI * EPS * EPS + 8 * M_PI * EPS));
        
        double y = x * gamma / (gamma - 1);
        x = Modulo(x);
        y = Modulo(y);
        
        Orbita(x, y, S);
        
        y = x / (1 - gamma);
        y = Modulo(y);
        
        OrbitaInst(x, y, S1);
    }

    S.close();
    S1.close();

    std::system("gnuplot pl_scr");

    return 0;
}