#include <iostream>
#include <string>
#include <cstdint>
#include <sstream>

int main() {
    uint64_t taille, profondeur, budget;
    uint64_t n = 0;
    //metriques
    uint64_t centiemes;
    uint64_t c;
    int p = 0;
    uint64_t s = 0;

    std::ostringstream out;

    std::cin >> taille >> profondeur >> budget;
    while (std::cin >> n) {
        c = n * taille * profondeur;
        centiemes = (c * 200 + 1048576) / (2 * 1048576);
        out << n << " COUT " << c << " MIO " << centiemes / 100 << '.'
            << (centiemes % 100 < 10 ? "0" : "") << centiemes % 100;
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
    std::cout << "SEUIL " << s << std::endl;

    return 0;
}