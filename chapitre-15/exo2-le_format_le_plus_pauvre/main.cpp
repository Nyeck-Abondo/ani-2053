#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdint>
#include <unordered_set>
#include <algorithm>

int main() {
    std::string line;
    std::string file, operation;
    uint64_t taille, n;
    uint64_t b = 0, t = 0, s = 0;
    bool isSource = false;
    std::vector<std::string> response, garde, lost;

    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        iss >> operation;
        if (operation == "FICHIER") {
            iss >> file >> taille >> n;
            std::string msg = file;
            if (taille >= 84 && taille == 84 + 50 * n) {
                msg += " BINAIRE";
                b++;
                uint64_t sommet = n * 3;
                msg += " " + std::to_string(n) + " TRIANGLES " + std::to_string(sommet) + " SOMMETS";
                s += sommet;
            }
            else {
                msg += " TEXTE";
                t++;
            }
            response.push_back(msg);
        }
        else if (operation == "EXPORT") {
            iss >> file >> n;
            std::string msg = file + " TAILLE ";
            uint64_t g = 84 + 50 * n;
            msg += std::to_string(g);
            response.push_back(msg);
        }
        else if (operation == "SOURCE") {
            isSource = true;
            std::string p;
            while (iss >> p) {
                if (p == "POSITION" || p == "NORMALE") {
                    garde.push_back(p);
                }
                else {
                    lost.push_back(p);
                }
            }
        }
    }
    //retrait des doublons s4il y en avait
    std::unordered_set<std::string> v;
    garde.erase(
    std::remove_if(garde.begin(), garde.end(), [&](const std::string s) {
        return !v.insert(s).second;
    }),
    garde.end()
);
    lost.erase(
    std::remove_if(lost.begin(), lost.end(), [&](const std::string s) {
        return !v.insert(s).second;
    }),
    lost.end()
);

    for (auto& r: response) {
        std::cout << r << std::endl;
    }
    if (isSource) {
        std::cout << "GARDE";
        if (garde.empty()) {
            std::cout << " AUCUNE" << std::endl;
        }
        else {
            for (auto& g : garde) {
                std::cout << " " << g;
            }
            std::cout << std::endl;
        }

        std::cout << "PERDU";
        if (lost.empty()) {
            std::cout << " AUCUNE"<< std::endl;
        }
        else {
            for (auto& l : lost) {
                std::cout << " " << l;
            }
            std::cout << std::endl;
        }   
    }

    std::cout << "BINAIRES " << b << std::endl;
    std::cout << "TEXTES " << t << std::endl;
    std::cout << "SOMMETS " << s << std::endl;
    return 0;
}