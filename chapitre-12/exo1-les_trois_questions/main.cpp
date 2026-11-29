#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>

int main () {
    std::vector<std::string> besoins, parties, intouchable;
    std::vector<std::string> reponse;
    std::string line, firstW, op, ready = "";
    int count, n, b, t, e;
    int revoir = 0, purs = 0, filets = 0, pret = 0;

    //remplissage des intouchables
    std::getline(std::cin, line);
    std::istringstream is(line);
    is >> firstW >> count;
    for (int i = 0; i < count; i++) {
        std::string file;
        is >> file;
        intouchable.push_back(file);
    }

    std::cin >> n;
    reponse.resize(n);
    std::cin.ignore();
    for (int j = 0; j < n; j++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        iss >> op >> b;
        besoins.resize(b);
        for (int i = 0; i <  b; i++) {
            iss >> besoins[i];
        }

        iss >> t;
        parties.resize(t);
        for (int i = 0; i < t; i++) {
            iss >> parties[i];
        }
        iss >> e;
        //boleens de verifications de Process
        bool isIntact = false, filetExist = false;
        bool review = false;
        //verifications et formation de la reponse
        reponse[j] = op;
        if (b == 0) {
            reponse[j] += " FICHIER_PUR";
            purs++;
        }
         
        for (int  i = 0; i < b; i++) {
            bool isGlue = besoins[i] == "FENETRE" || besoins[i] == "SOURIS" || besoins[i] == "CLAVIER" || besoins[i] == "GPU";
            bool isSplit = besoins[i] == "DISQUE" || besoins[i] == "HORLOGE" || besoins[i] == "RESEAU";
            if (isGlue) {
                reponse[j] += " GLUE"; 
                break;
            }
            else {
                if (i == b - 1 && !isGlue && !isSplit) {
                    reponse[j] += " FICHIER_PUR";
                    purs++;
                }
            }
        }

        for (int i = 0; i < b; i++) {
            if (besoins[i] == "DISQUE" || besoins[i] == "HORLOGE" || besoins[i] == "RESEAU") {
                reponse[j] += " DECOUPER";
                break;
            }
        }
        for (int i = 0; i < t; i++) {
            for (int p = 0; p < intouchable.size(); p++) {
                if (intouchable[p] ==  parties[i]) {
                    reponse[j] += " REVOIR " + intouchable[p];
                    review = true;
                    revoir++;
                    break;
                }
            }
            if (review)
                break;
        }
        if (!review) {
            reponse[j] += " INTACT";
            isIntact = true;
            review = false;
        }
        if (e == 0) {
            reponse[j] += " FILET_D_ABORD";
            filets++;
        }
        else {
            reponse[j] += " FILET_EXISTANT";
            filetExist = true;
        }

        if (filetExist && isIntact) {
            pret++;
            ready += " " + op;
        }
        besoins.clear();
        parties.clear();
    }
    for (auto& l : reponse) {
        std::cout << l << std::endl;
    }

    std::string resp = std::to_string(pret);
    std::cout << "PURS " << purs << std::endl;
    std::cout << "A_REVOIR " << revoir << std::endl;
    std::cout << "FILETS_A_POSER " << filets << std::endl;
    std::cout  << "PRETS" << (ready == "" ? " AUCUN" : ready);

    return 0;
}