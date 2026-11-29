#include <iostream>
#include <string>
#include <sstream>

int main() {
    std::string line, mot1, mot2;
    std::string path, operation;
    int I, t = 0, E = 0, d;
    int saves = 0, echecs = 0;
    bool change = false;
    std::string diskState = "OK";

    std::getline(std::cin, line);
    std::istringstream is(line);
    is >> mot1 >> I >> mot2 >> path;

    //lecture des entrees
    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        iss >> operation;
        if (operation == "TICK") {
            iss >> d;
            if (d > 0) {
                E += d;
                t += d;
            }
            if (change && E >= I) {
                if (diskState == "OK") {
                    std::cout << t << " SECOURS\n";
                    E = 0;
                    change = false;
                    saves++;
                } else  {
                    std::cout << t << " ECHEC\n";
                    echecs++;
                }
            }
        }
        else if (operation == "TOUCH") {
            change = true;
        }
        else if (operation == "CTRL_S") {
            if (diskState == "OK") {
                std::cout << t << " MANUELLE\n";
                E = 0;
            }
            else {
                std::cout << t << " MANUELLE_ECHEC\n";
                echecs++;
            }
        }
        else if (operation == "DISQUE") {
            iss >> diskState;
        }
    }

    std::cout << "SAUVEGARDES " << saves << std::endl;
    std::cout << "ECHECS " << echecs << std::endl;
    std::cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << std::endl;
    std::cout << "SECOURS_NOM " << (path == "-" ? "planche-sans-nom.nkref" : path) << ".auto" << std::endl;

    return 0;
}