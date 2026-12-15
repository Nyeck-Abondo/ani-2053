#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdint>
#include <algorithm>
#include <cmath>

#define EPSILON 0.00001f

int main() {
    std::string folder, line, type;
    std::vector<std::string> Folders;
    int n, lines;
    int f = 0, l = 0;
    float r = 0, g = 0;
    std::cin >> n;
    std::cin.ignore();

    for (int i = 0; i < n; i++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        iss >> folder >> lines >> type;

        //traitement du nom de DossierDe
        if (type != "PROJET") {
            size_t index = folder.rfind('/');
            if (index != std::string::npos) {
                std::string fld = folder.substr(0, index);
                Folders.push_back(fld);
            }
            else {
                Folders.push_back(".");
            }
        }

        //traitement des compteurs
        if (type == "REGLES")
        r += lines;
        else if (type == "GLUE")
        g += lines;
    }

    f = Folders.size();
    l = r + g;
    std::cout << "FICHIERS " << f << std::endl;
    std::cout << "LIGNES " << l << std::endl;
    std::cout << "REGLES "  << r << std::endl;
    std::cout << "GLUE " << g << std::endl; 

    //calcul du rapport
    float k = 0;
    if (r == 0 && g == 0)
    std::cout << "RAPPORT AUCUN" << std::endl;
    else if (r == 0 && g != 0)
    std::cout << "RAPPORT SANS_REGLES" << std::endl;
    else if (g == 0 && r != 0)
    std::cout << "RAPPORT SANS_GLUE" << std::endl;
    else if (g >= r) {
        k = static_cast<float>(g / r);
        float z = std::ceil(k);
        if ((z - k) <= 0.5f)
            k = std::ceil(k);
        else
            k = std::floor(k);
        std::cout << "RAPPORT 1:" << k << std::endl; 
    }
    else {
        k = r / g;
        float z = std::ceil(k);
        if ((z - k) <= 0.5f)
        k = std::ceil(k);
        else
        k = std::floor(k);
        std::cout << "RAPPORT 1:" << k << std::endl; 
    }

    //elimination des doublons dans le tqblequ de dossiers
    std::sort(Folders.begin(), Folders.end());
    auto last = std::unique(Folders.begin(), Folders.end());
    Folders.erase(last, Folders.end());

    std::cout << "DOSSIERS " << Folders.size() << std::endl;
    if (Folders.size() == 0)
    std::cout << "LECTURE AUCUNE" << std::endl;
    else if (Folders.size() >= 2)
    std::cout << "LECTURE PAR_DOSSIERS" << std::endl;
    else {
        std::cout <<"LECTURE BOUT_EN_BOUT" << std::endl;
    }
    return 0;
}