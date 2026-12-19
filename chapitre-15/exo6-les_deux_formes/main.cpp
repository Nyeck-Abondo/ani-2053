#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <unordered_set>
#include <algorithm>

int main() {
    int n, m, taille, k;
    int x = 0, y = 0;
    int i = 0, p = 0;

    std::string line, operation;
    std::vector<std::string> response;
    std::vector<std::string> opKind;

    std::cin >> n >> taille >> m;
    std::cin.ignore();

    for (int j = 0; j < m; j++) {
        std::getline(std::cin, line);
        std::istringstream is(line);
        is >> operation >> k;
        std::string msg = operation;
        if (operation == "DEPLACER") {
            opKind.push_back(operation);
            int inv = 8 + 4 * k;
            int ins = n * taille;
            x += inv;
            y += ins;
            msg += " INVERSE " + std::to_string(inv) + " INSTANTANE " + std::to_string(ins);
            if (inv < ins) {
                msg += " RETENU INVERSE";
                x += inv;
            }
            else {
                msg += " RETENU INSTANTANE";
                y += ins;
                p++;
            }
            response.push_back(msg);
        }
        if (operation == "TOURNER") {
            opKind.push_back(operation);
            int inv = 4 + 4 * k;
            int ins = n * taille;
            x += inv;
            y += ins;
            msg += " INVERSE " + std::to_string(inv) + " INSTANTANE " + std::to_string(ins);
            if (inv < ins) {
                msg += " RETENU INVERSE";
            }
            else {
                msg += " RETENU INSTANTANE";
                p++;
            }
            response.push_back(msg);
        }
        if (operation == "REORDONNER") {
            opKind.push_back(operation);
            int inv = 8;
            int ins = n * taille;
            x += inv;
            y += ins;
            msg += " INVERSE " + std::to_string(inv) + " INSTANTANE " + std::to_string(ins);
            if (inv < ins) {
                msg += " RETENU INVERSE";
            }
            else {
                msg += " RETENU INSTANTANE";
                p++;
            }
            response.push_back(msg);
        }
        if (operation == "SUPPRIMER") {
            opKind.push_back(operation);
            int inv = k * (taille + 4);
            int ins = n * taille;
            x += inv;
            y += ins;
            msg += " INVERSE " + std::to_string(inv) + " INSTANTANE " + std::to_string(ins);
            if (inv < ins) {
                msg += " RETENU INVERSE";
            }
            else {
                msg += " RETENU INSTANTANE";
                p++;
            }
            response.push_back(msg);
            n -= k;
        }
        if (operation == "RANGER") {
            opKind.push_back(operation);
            int inv = k * 12;
            int ins = n * taille;
            x += inv;
            y += ins;
            msg += " INVERSE " + std::to_string(inv) + " INSTANTANE " + std::to_string(ins);
            if (inv < ins) {
                msg += " RETENU INVERSE";
            }
            else {
                msg += " RETENU INSTANTANE";
                p++;
            }
            response.push_back(msg);
        }
        if (operation == "AJOUTER") {
            opKind.push_back(operation);
            int inv = k * 4;
            int ins = n * taille;
            x += inv;
            y += ins;
            msg += " INVERSE " + std::to_string(inv) + " INSTANTANE " + std::to_string(ins);
            if (inv < ins) {
                msg += " RETENU INVERSE";
            }
            else {
                msg += " RETENU INSTANTANE";
                p++;
            }
            response.push_back(msg);
            n += k;
        }
    }

    for (auto& r : response) {
        std::cout << r << std::endl;
    }

    //Ordonnancement de types d'op
    std::unordered_set<std::string> v;
    opKind.erase(
    std::remove_if(opKind.begin(), opKind.end(), [&] (const std::string& s) {
        return !v.insert(s).second;
    }),
    opKind.end()
);

    i = opKind.size();
    std::cout << "TOTAL_INVERSE " << x << std::endl;
    std::cout << "TOTAL_INSTANTANE " << y << std::endl;
    std::cout << "INVERSES_A_ECRIRE " << i << std::endl;
    std::cout << "PLUS_CHERES " << p << std::endl;
    std::cout << "ELEMENTS " << n << std::endl;

    return 0;
}