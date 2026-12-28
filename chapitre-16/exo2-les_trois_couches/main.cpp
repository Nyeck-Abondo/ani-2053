#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <algorithm>
#include <set>

struct Component {
    std::string nom;
    int couche;
};
struct Cmd {
    std::string nom, a, b;
};

int main() {
    std::string line, com, a, b;
    std::string msg;
    int x = 0, y = 0, z = 0, g = 0, h = 0, m = 0;
    std::vector<Component> allC;
    std::vector<std::string> reponse;
    std::vector<std::string> toReview;
    std::vector<Cmd> comd;

    while (std::getline(std::cin, line)) {
        std::istringstream is(line);
        is >> com;
        if (com == "COMPOSANT") {
            Component c;
            is >> c.nom >> c.couche;
            if (c.couche == 1) {
                x++;
            }
            else if (c.couche == 2) {
                y++;
            }
            else if (c.couche == 3) {
                z++;
            }
            allC.push_back(c);
        }
        else if (com == "UTILISE" || com == "TESTE") {
            Cmd c;
            c.nom = com;
            is >> c.a >> c.b;
            comd.push_back(c);

        }
    }

    for (auto p : comd) {
        if (p.nom == "UTILISE") {
            msg = "UTILISE " + p.a + " " + p.b;
            auto it = std::find_if(allC.begin(), allC.end(), [&] (Component& c) {
                return c.nom == p.a;
            });
            auto op = std::find_if(allC.begin(), allC.end(), [&] (Component& c) {
                return c.nom == p.b;
            });
            if (it == allC.end() || op == allC.end()) {
                msg += " INCONNU";
                h++;
            }
            else if (it->couche < op->couche) {
                msg += " MONTEE";
                m++;
                toReview.push_back(it->nom);
            }
            else {
                msg += " OK";
            }
            reponse.push_back(msg);
        }
        else if (p.nom == "TESTE") {
            msg = "TESTE " + p.a + " " + p.b;
            auto it = std::find_if(allC.begin(), allC.end(), [&] (Component& c) {
                return c.nom == p.a;
            });
            if (it == allC.end()) {
                msg += " INCONNU";
                h++;
            }
            else if (it->couche <= 2) {
                msg += " GARDE_FOU";
                g++;
                toReview.push_back(it->nom);
            }
            else {
                msg += " OK";
            }
            reponse.push_back(msg);
        }
    }

    //trie des wlwent a revoir
    std::set<std::string> view;
    toReview.erase(
        std::remove_if(toReview.begin(), toReview.end(), [&] (std::string& s) {
            return !view.insert(s).second;
        }),
        toReview.end()
    );

    for (auto& r : reponse) {
        std::cout << r << std::endl;
    }
    std::cout << "COUCHE1 " << x << std::endl;
    std::cout << "COUCHE2 " << y << std::endl;
    std::cout << "COUCHE3 " << z << std::endl;
    std::cout << "MONTEES " << m << std::endl;
    std::cout << "GARDE_FOU " << g << std::endl;
    std::cout << "INCONNUS " << h << std::endl;
    std::cout << "A_REVOIR";

    if (toReview.empty()) {
        std::cout << " AUCUN";
    }
    else {
        for (auto& r : toReview) {
            std::cout << " " << r;
        }
    }

    std::cout << std::endl;
    return 0;
}
