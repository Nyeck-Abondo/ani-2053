#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

struct Correction {
    std::string nom;
    int valeur = 0, cout = 0;
};

int main() {
    std::vector<Correction> allC;
    std::vector<std::string> graves;
    std::string heure, genre, nom, premiere = "AUCUNE";
    int secondes = 0, valeur = 0, cout = 0;
    int n = 0, h = 0, q = 0, c = 0, x = 0, a = 0, u = 0;

    while (std::cin >> heure >> genre >> secondes >> valeur >> cout >> nom) {
        if (genre == "HESITATION" && secondes < 3) continue;
        n++;
        if (genre == "HESITATION") h++;
        else if (genre == "QUESTION") q++;
        else if (genre == "CONTOURNEMENT") c++;
        else if (genre == "NON_ESSAYE") x++;
        else if (genre == "ABANDON") {
            a++;
            graves.push_back(nom);
        }
        else if (genre == "ANNULATION") {
            u++;
            if (premiere == "AUCUNE") premiere = heure;
        }

        auto it = std::find_if(allC.begin(), allC.end(), [&] (Correction& d) {
            return d.nom == nom;
        });
        if (it == allC.end()) {
            Correction k = {nom, valeur, cout};
            allC.push_back(k);
        }
        else {
            it->valeur = std::max(it->valeur, valeur);
        }
    }

    std::vector<Correction> jour, ensuite;
    for (auto& k : allC) {
        if (k.cout <= 5) jour.push_back(k);
        else ensuite.push_back(k);
    }
    std::stable_sort(ensuite.begin(), ensuite.end(), [] (const Correction& g, const Correction& d) {
        if (g.valeur != d.valeur) return g.valeur > d.valeur;
        return g.cout < d.cout;
    });

    std::cout << "NOTES " << n << std::endl;
    std::cout << "HESITATIONS " << h << std::endl;
    std::cout << "QUESTIONS " << q << std::endl;
    std::cout << "CONTOURNEMENTS " << c << std::endl;
    std::cout << "NON_ESSAYES " << x << std::endl;
    std::cout << "ABANDONS " << a << std::endl;
    std::cout << "ANNULATIONS " << u << std::endl;
    std::cout << "PREMIERE_ANNULATION " << premiere << std::endl;

    std::cout << "LE_PLUS_GRAVE";
    if (graves.empty()) std::cout << " AUCUN";
    for (auto& g : graves) std::cout << " " << g;
    std::cout << std::endl;

    std::cout << "JOUR_MEME";
    if (jour.empty()) std::cout << " AUCUN";
    for (auto& k : jour) std::cout << " " << k.nom;
    std::cout << std::endl;

    std::cout << "ENSUITE";
    if (ensuite.empty()) std::cout << " AUCUN";
    for (auto& k : ensuite) std::cout << " " << k.nom;
    std::cout << std::endl;
    return 0;
}
