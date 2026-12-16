#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

int main() {
    std::string line;
    std::vector<std::string> membres;
    std::vector<std::string> publiques;
    std::vector<std::string> appelants;   // chemins, avant dédoublonnage
    std::vector<std::string> applications;
    int corps = 0;
    bool moteur = false;

    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string genre;
        iss >> genre;

        if (genre == "MEMBRE") {
            std::string nom;
            iss >> nom;
            if (std::find(membres.begin(), membres.end(), nom) == membres.end())
                membres.push_back(nom);
        }
        else if (genre == "METHODE") {
            std::string nom, acces;
            iss >> nom >> acces;
            if (acces == "PUBLIQUE" &&
                std::find(publiques.begin(), publiques.end(), nom) == publiques.end())
                publiques.push_back(nom);
        }
        else if (genre == "CORPS") {
            std::string nom;
            int lignes = 0;
            iss >> nom >> lignes;
            corps += lignes;
        }
        else if (genre == "APPEL") {
            std::string chemin;
            iss >> chemin;
            appelants.push_back(chemin);
        }
    }

    // appelants différents
    std::sort(appelants.begin(), appelants.end());
    auto it = std::unique(appelants.begin(), appelants.end());
    appelants.erase(it, appelants.end());

    // rangement par préfixe de chemin
    for (auto& chemin : appelants) {
        auto first = chemin.find('/');
        std::string dossier = chemin.substr(0, first);

        if (dossier == "Engine" || dossier == "Kernel") {
            moteur = true;
        }
        else if (dossier == "Applications") {
            std::string reste = chemin.substr(first + 1);
            std::string app = reste.substr(0, reste.find('/'));
            if (std::find(applications.begin(), applications.end(), app) == applications.end())
                applications.push_back(app);
        }
    }

    std::cout << "POSSEDE " << membres.size();
    for (auto& m : membres)
        std::cout << " " << m;
    std::cout << std::endl;

    std::cout << "APPELE_PAR ";
    if (appelants.empty())
        std::cout << "PERSONNE";
    else if (moteur)
        std::cout << "MOTEUR";
    else if (applications.size() == 1)
        std::cout << "UNE_APPLICATION " << applications[0];
    else
        std::cout << "APPLICATIONS " << applications.size();
    std::cout << std::endl;

    std::cout << "APPELANTS " << appelants.size() << std::endl;

    std::cout << "PROMET " << publiques.size();
    for (auto& p : publiques)
        std::cout << " " << p;
    std::cout << std::endl;

    std::cout << "CORPS_EVITES " << corps << std::endl;
    std::cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << std::endl;

    return 0;
}