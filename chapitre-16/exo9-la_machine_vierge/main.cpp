#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <string>

struct Besoin {
    std::string nom, moment;
};

int main() {
    std::vector<Besoin> allB;
    std::vector<std::string> dossier, moments = {"LANCEMENT"}, risques;
    std::string line, op;
    int essais = 0, ajoutes = 0;

    while (std::getline(std::cin, line)) {
        std::istringstream is(line);
        if (!(is >> op)) continue;
        if (op == "BESOIN") {
            Besoin b;
            is >> b.nom >> b.moment;
            allB.push_back(b);
        }
        else if (op == "LIVRE") {
            std::string nom;
            is >> nom;
            dossier.push_back(nom);
        }
        else if (op == "SEANCE") {
            std::string action;
            while (is >> action) moments.push_back(action);
        }
    }

    auto contient = [] (const std::vector<std::string>& liste, const std::string& nom) {
        return std::find(liste.begin(), liste.end(), nom) != liste.end();
    };

    for (auto& b : allB) {
        if (!contient(moments, b.moment) && !contient(dossier, b.nom) && !contient(risques, b.nom)) {
            risques.push_back(b.nom);
        }
    }

    bool reussi = false;
    while (!reussi) {
        essais++;
        reussi = true;
        for (auto& m : moments) {
            auto it = std::find_if(allB.begin(), allB.end(), [&] (Besoin& b) {
                return b.moment == m && !contient(dossier, b.nom);
            });
            if (it != allB.end()) {
                std::cout << "ESSAI " << essais << " " << m << " MANQUE " << it->nom << std::endl;
                dossier.push_back(it->nom);
                ajoutes++;
                reussi = false;
                break;
            }
        }
    }

    std::cout << "ESSAI " << essais << " OK" << std::endl;
    std::cout << "ESSAIS " << essais << std::endl;
    std::cout << "AJOUTES " << ajoutes << std::endl;
    std::cout << "RISQUES";
    if (risques.empty()) std::cout << " AUCUN";
    for (auto& r : risques) std::cout << " " << r;
    std::cout << std::endl;
    return 0;
}