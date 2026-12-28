#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

int main() {
    std::vector<std::string> excuses = {"désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"};
    std::vector<std::string> promesses = {"bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"};
    std::vector<std::string> jargons = {"texture", "sérialiser", "sérialisation", "importer", "instance", "compiler", "pointeur", "mémoire", "bibliothèque", "shader"};
    std::vector<std::string> signes = {"’", "‘", "“", "”", "«", "»", "…", "–", "—"};
    std::string separateurs = " \t\r'\"";
    std::string line;
    int n = 0, x = 0, p = 0, j = 0;
    bool propre = true;

    auto contient = [] (const std::vector<std::string>& liste, const std::string& mot) {
        return std::find(liste.begin(), liste.end(), mot) != liste.end();
    };

    while (std::getline(std::cin, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        n++;

        for (auto& s : signes) {
            auto pos = line.find(s);
            while (pos != std::string::npos) {
                line.replace(pos, s.size(), " ");
                pos = line.find(s);
            }
        }

        std::vector<std::string> mots;
        std::string mot;
        for (char c : line) {
            if (separateurs.find(c) == std::string::npos) {
                if (c >= 'A' && c <= 'Z') mot += c - 'A' + 'a';
                else mot += c;
            }
            else if (!mot.empty()) {
                mots.push_back(mot);
                mot.clear();
            }
        }
        if (!mot.empty()) mots.push_back(mot);

        bool excuse = false, promesse = false, jargon = false;
        for (auto& m : mots) {
            bool annee = m.size() == 4 && m.compare(0, 2, "20") == 0
                && m.find_first_not_of("0123456789") == std::string::npos;
            if (contient(excuses, m)) excuse = true;
            if (contient(promesses, m) || annee) promesse = true;
            if (contient(jargons, m)) jargon = true;
        }

        std::cout << n;
        if (excuse) {
            std::cout << " EXCUSE";
            x++;
        }
        if (promesse) {
            std::cout << " PROMESSE";
            p++;
        }
        if (jargon) {
            std::cout << " JARGON";
            j++;
        }
        if (!excuse && !promesse && !jargon) std::cout << " OK";
        else propre = false;
        std::cout << std::endl;
    }

    std::cout << "LIGNES " << n << std::endl;
    std::cout << "EXCUSES " << x << std::endl;
    std::cout << "PROMESSES " << p << std::endl;
    std::cout << "JARGONS " << j << std::endl;
    std::cout << "LONGUEUR " << (n > 20 ? "TROP_LONG" : "OK") << std::endl;
    std::cout << "VERDICT ";
    if (n == 0) std::cout << "VIDE";
    else if (propre && n <= 20) std::cout << "HONNETE";
    else std::cout << "A_RECRIRE";
    std::cout << std::endl;
    return 0;
}