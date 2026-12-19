#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>

int main() {
    int taille, profondeur, budget;
    uint64_t n = 0;
    //metriques
    float mio;
    uint64_t c;
    int p = 0, s = 0;
    std::vector<std::string> response;
    auto arrondi = [&] (float f) {
        return std::ceil((f * 1000.0f) - 1.e-9) / 1000;
    };
    
    std::ostringstream out;
    out << std::fixed << std::setprecision(2);
    
    std::cin >> taille >> profondeur >> budget;
    while (std::cin >> n) {
        std::string msg;
        c = n * taille * profondeur;
        mio = (float)c / 1048576.0f;
        mio = arrondi(mio);
        out << n << " COUT " <<  c << " MIO " << mio;
        if (c <= budget) {
            out << " VERDICT INSTANTANE" << "\n";
        } 
        else {
            out << " VERDICT INVERSE" << "\n";
        }
        p++;
    }
    
    std::cout << out.str();
    
    s = budget / (taille * profondeur);
    std::cout << "PLANCHES " << p << std::endl;
    std::cout << "PAR_ELEMENT " << taille * profondeur << std::endl;
    std::cout << "SEUIL "  << std::ceil(s) << std::endl;
        
    return 0;
}
