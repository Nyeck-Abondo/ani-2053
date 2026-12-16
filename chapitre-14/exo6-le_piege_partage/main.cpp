#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

struct Piege {
    std::string etiquette;
    std::vector<std::string> applications;  // applications différentes
    int commentaires = 0;                   // nombre de lignes de commentaire
};

struct Correction {
    std::string etiquette;
    std::string endroit;
    int appelants = 0;
};

int main() {
    int n = 0, m = 0;
    std::string line;
    std::vector<Piege> pieges;              // ordre de première apparition
    std::vector<Correction> corrections;

    std::cin >> n;
    std::cin.ignore();

    for (int i = 0; i < n; i++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        std::string app, lieu, etiquette;
        iss >> app >> lieu >> etiquette;

        auto it = std::find_if(pieges.begin(), pieges.end(), [&](Piege& p) {
            return p.etiquette == etiquette;
        });
        if (it == pieges.end()) {
            pieges.emplace_back();
            pieges.back().etiquette = etiquette;
            it = pieges.end() - 1;
        }
        it->commentaires++;
        if (std::find(it->applications.begin(), it->applications.end(), app) == it->applications.end())
            it->applications.push_back(app);
    }

    std::cin >> m;
    std::cin.ignore();

    for (int i = 0; i < m; i++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        Correction c;
        iss >> c.etiquette >> c.endroit >> c.appelants;
        corrections.push_back(c);
    }

    int bibliotheque = 0, locaux = 0, evites = 0, casseTotal = 0;

    for (auto& p : pieges) {
        int k = p.applications.size();

        if (k < 2) {
            std::cout << p.etiquette << " LOCAL " << k << std::endl;
            locaux++;
            continue;
        }

        bibliotheque++;
        evites += p.commentaires;

        // correction la moins coûteuse, première en cas d'égalité
        const Correction* best = nullptr;
        for (auto& c : corrections) {
            if (c.etiquette != p.etiquette)
                continue;
            if (best == nullptr || c.appelants < best->appelants)
                best = &c;
        }

        std::cout << p.etiquette << " BIBLIOTHEQUE " << k << " CORRIGER ";
        if (best == nullptr) {
            std::cout << "AUCUN" << std::endl;
        }
        else {
            std::cout << best->endroit << " CASSE " << best->appelants << std::endl;
            casseTotal += best->appelants;
        }
    }

    std::cout << "BIBLIOTHEQUE " << bibliotheque << std::endl;
    std::cout << "LOCAUX " << locaux << std::endl;
    std::cout << "COMMENTAIRES_EVITES " << evites << std::endl;
    std::cout << "CASSE_TOTAL " << casseTotal << std::endl;

    return 0;
}