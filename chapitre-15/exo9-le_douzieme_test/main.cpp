#include <iostream>
#include <vector>
#include <string>
#include <sstream>

int main() {
    int profondeur, courant;
    std::vector<int> passe, future;
    std::string line, op;
    int geste = 0, g;
    std::ostringstream out;
    //metriques
    int e = 0, u = 0, o = 0;
    
    std::cin >> profondeur >> courant;
    std::cin.ignore();
    
    while(std::getline(std::cin, line)) {
        std::istringstream is(line);
        is >> op;
        if (op == "AVANT") {
            is >> g;
            if (g == geste && g != 0 && !passe.empty()) {
                u++;
            }
            else {
                passe.push_back(courant);
                if(passe.size() > profondeur) {
                    passe.erase(passe.begin());
                    o++;
                }
                geste = g;
                e++;
                future.clear();
            }
        }
        else if (op == "POSER") {
            is >> g;
            courant = g;
        }
        else if (op == "FIN") {
            geste = 0;
        }
        else if (op ==  "ANNULER") {
            if (passe.empty()) {
                out << "ANNULER RIEN" << "\n";
            }
            else {
                future.push_back(courant);
                courant = passe.back();
                passe.pop_back();
                geste = 0;
                out << "ANNULER " << courant << "\n";
            }
        }
        else if (op == "REFAIRE") {
            if (future.empty()) {
                out << "REFAIRE RIEN" << "\n";
            }
            else {
                passe.push_back(courant);
                courant = future.back();
                future.pop_back();
                geste = 0;
                out << "REFAIRE " << courant << "\n";
            }
        }
        else if (op == "VIDER") {
            geste = 0;
            future.clear();
            passe.clear();
        }
    }
    
    std::cout << out.str();
    
    std::cout << "VALEUR " << courant << std::endl;
    std::cout << "PASSES " << passe.size() << std::endl;
    std::cout << "FUTURS " << future.size() << std::endl;
    std::cout << "EMPILES " << e << std::endl;
    std::cout << "FUSIONNES " << u << std::endl;
    std::cout << "OUBLIES " << o << std::endl;    
    
    return 0;
}