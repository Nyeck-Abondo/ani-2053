#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <string>

struct Connection {
    std::string name;
    std::string type;
    std::string source = ""; //cas de l'entree
    bool faute = false;
};

struct Convers {
    std::string de, vers;
};

struct Node {
    std::string nom;
    std::vector<Connection> entres;
    std::vector<Connection> sorties;
};

int main() {
    std::string politique, msg, line, op;
    std::vector<Node> allN;
    std::vector<Convers> allC;
    std::vector<std::string> reponse;
    int k = 0, f = 0, s = 0;
    std::string n, a, b, en;

    std::cin >> politique;
    std::cin.ignore();
    while (std::getline(std::cin, line)) {
        std::istringstream is(line);
        is >> op;
        if (op == "NOEUD") {
            Node n;
            is >> n.nom;
            allN.push_back(n);
        }
        else if (op == "SORTIE") {
            is >> n >> a >> b;
            auto it = std::find_if(allN.begin(), allN.end(), [&] (Node& d) {
                return d.nom == n;
            });
            Connection c;
            c.name = a;
            c.type = b;
            it->sorties.push_back(c);
        }
        else if (op == "ENTREE") {
            is >> n >> a >> b;
            auto it = std::find_if(allN.begin(), allN.end(), [&] (Node& d) {
                return d.nom == n;
            });
            Connection c;
            c.name = a;
            c.type = b;
            it->entres.push_back(c);
        }
        else if (op == "CONVERSION") {
            is >> a >> b;
            Convers k = {a, b};
            allC.push_back(k);
        }
        else if (op == "LIER") {
            is >> a >> n >> b >> en;
            msg = "LIER " + a + " "+ n + " " + b + " " + en;
            auto it = std::find_if(allN.begin(), allN.end(), [&] (Node& d) {
                return d.nom == a;
            });
            auto q = std::find_if(allN.begin(), allN.end(), [&] (Node& d) {
                return d.nom == b;
            });
            if (it == allN.end() || q == allN.end()) {
                msg += " REFUSE NOEUD_INCONNU";
                reponse.push_back(msg);
            }
            else if (it == q) {
                msg += " REFUSE MEME_NOEUD";
                reponse.push_back(msg);
            }
            else if (it != allN.end() && q != allN.end()) {
                //recherche des SORTIE
                auto p = std::find_if(it->sorties.begin(), it->sorties.end(), [&] (Connection& f){
                    return f.name == n;
                });
                auto v = std::find_if(q->entres.begin(), q->entres.end(), [&] (Connection& f){
                    return f.name == en;
                });

                if (p == it->sorties.end() || v == q->entres.end()) {
                    auto w = std::find_if(it->entres.begin(), it->entres.end(), [&] (Connection& f){
                        return f.name == n;
                    });
                    auto z = std::find_if(q->sorties.begin(), q->sorties.end(), [&] (Connection& f){
                        return f.name == en;
                    });
                    if (w != it->entres.end() || z != q->sorties.end()) msg += " REFUSE SENS";
                    else msg += " REFUSE PRISE_INCONNUE";
                    reponse.push_back(msg);
                    continue;
                }

                auto f = std::find_if(allC.begin(), allC.end(), [&] (Convers& x) {
                    return x.de == p->type && x.vers == v->type;
                });
                bool faute = p->type != v->type && f == allC.end();

                if (faute && politique == "EMPECHER") {
                    reponse.push_back(msg + " REFUSE TYPE");
                    continue;
                }

                // b est-il déjà en amont de a ?
                std::vector<std::string> pile = {a};
                bool boucle = false;
                while (!pile.empty() && !boucle) {
                    std::string courant = pile.back();
                    pile.pop_back();
                    if (courant == b) {
                        boucle = true;
                        break;
                    }
                    auto d = std::find_if(allN.begin(), allN.end(), [&] (Node& x) {
                        return x.nom == courant;
                    });
                    for (auto& e : d->entres) {
                        if (!e.source.empty()) pile.push_back(e.source);
                    }
                }
                if (boucle) {
                    reponse.push_back(msg + " REFUSE BOUCLE");
                    continue;
                }

                msg += (faute && politique == "SIGNALER") ? " ROUGE" : " ACCEPTE";
                if (!v->source.empty()) msg += " REMPLACE";
                v->source = a;
                v->faute = faute;
                reponse.push_back(msg);
            }
        }
    }
    
    for (auto& r : reponse) {
        std::cout << r << std::endl;
    }

    // liens restants et liens fautifs
    for (auto& d : allN) {
        for (auto& e : d.entres) {
            if (!e.source.empty()) {
                k++;
                if (e.faute) f++;
            }
        }
    }
    if (politique == "SIGNALER") s = f;

    // ordre d'évaluation, par passes
    std::vector<std::string> ordre;
    auto ecrit = [&] (const std::string& nom) {
        return std::find(ordre.begin(), ordre.end(), nom) != ordre.end();
    };
    while (ordre.size() < allN.size()) {
        for (auto& d : allN) {
            if (ecrit(d.nom)) continue;
            bool pret = std::all_of(d.entres.begin(), d.entres.end(), [&] (Connection& e) {
                return e.source.empty() || ecrit(e.source);
            });
            if (pret) ordre.push_back(d.nom);
        }
    }

    std::cout << "LIENS " << k << std::endl;
    std::cout << "FAUTIFS " << f << std::endl;
    std::cout << "SIGNALES " << s << std::endl;
    std::cout << "ORDRE";
    if (ordre.empty()) std::cout << " AUCUN";
    for (auto& nom : ordre) std::cout << " " << nom;
    std::cout << std::endl;
    std::cout << "EXECUTION " << (f > 0 ? "ECHEC" : "OK") << std::endl;

    return 0;
}