#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

int main() {
    std::string line;
    std::vector<std::string> folders;
    std::vector<std::string> listFolder;
    //compteurs
    int r = 0, d = 0, fle = 0;

    while (std::getline(std::cin, line)) {
        std::string f;
        std::istringstream iss(line);
        if (!(iss >> f))
            continue;   // ligne vide : ce n'est pas un fichier

        // decoupage au premier slash
        auto first = f.find('/');
        if (first != std::string::npos) {
            f = f.substr(0, first);
            listFolder.push_back(f);
        }
        else {
            r++;
        }
    }

    std::sort(listFolder.begin(), listFolder.end());
    folders = listFolder;
    auto it = std::unique(folders.begin(), folders.end());
    folders.erase(it, folders.end());

    d = folders.size();
    fle = r + listFolder.size();

    // effectif de chaque dossier, par ordre ascii
    std::vector<int> counts;
    for (auto& f : folders)
        counts.push_back(std::count(listFolder.begin(), listFolder.end(), f));

    for (int i = 0; i < d; i++)
        std::cout << folders[i] << " " << counts[i] << std::endl;

    // debordement
    std::string deborde = "AUCUN";
    if (d >= 2) {
        int imax = std::max_element(counts.begin(), counts.end()) - counts.begin();
        bool ok = counts[imax] >= 6;
        for (int i = 0; i < d && ok; i++) {
            if (i != imax && counts[imax] < 3 * counts[i])
                ok = false;
        }
        if (ok)
            deborde = folders[imax];
    }

    std::cout << "RACINE " << r << std::endl;
    std::cout << "DOSSIERS " << d << std::endl;
    std::cout << "FICHIERS " << fle << std::endl;
    std::cout << "DEBORDE " << deborde << std::endl;

    return 0;
}