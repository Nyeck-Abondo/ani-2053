#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::string line, header;
    std::string name, a, l, e, t;
    int c1, c2, c3, c4;
    int count = 1, n;
    std::string stage;
    int q = 0, qt = 0;
    //metriques
    int chezVous = 0, enDessous  = 0;
    //defatus de plus d4une heures
    std::vector<std::string> defs;
    std::vector<std::string> output;
    bool vous = false;
    bool dessous = false;

    std::getline(std::cin, line);
    std::istringstream is(line);
    is >> header >> c1 >> c2 >> c3 >> c4;

    std::cin >> n;
    std::cin.ignore();

    for (count  = 0; count < n; count++) {
        if (!std::getline(std::cin, line)) break;
        std::istringstream iss(line);
        iss >> name >> header >> a >> header >> l >> header >> e >> header >> t;
        if (a == "NON") {
            q = c1;
            qt += q;
            std::string ot = name + " CHEZ_VOUS 1 ";
            ot += std::to_string(q);
            output.push_back(ot);
            if (q > 60 && !vous) {
                defs.push_back("CHEZ_VOUS");
                vous = true;
            }
            chezVous++;
            continue;
        }
        else if (l == "NON") {
            q = c1 + c2;
            qt += q;
            std::string ot = name + " EN_DESSOUS 2 ";
            ot += std::to_string(q);
            output.push_back(ot);
            if (!dessous && q > 60) {
                defs.push_back("EN_DESSOUS");
                dessous = true;
            }
            enDessous++;
            continue;
        }
        else if (e == "ECHOUE") {
            q = c1 + c2 + c3;
            qt += q;
            std::string ot = name + " EN_DESSOUS 3 ";
            ot += std::to_string(q);
            output.push_back(ot);
            std::cout << name << " EN_DESSOUS 3 " << q <<std::endl;
            if (!dessous && q > 60) {
                defs.push_back("EN_DESSOUS");
                dessous = true;
            }
            enDessous++;
            continue;
        }
        else if (t == "REPRODUIT") {
            q = c1 + c2 + c3 + c4;
            qt += q;
            std::string ot = name + " EN_DESSOUS 4 ";
            ot += std::to_string(q);
            output.push_back(ot);
            std::cout << name << " EN_DESSOUS 4 " << q <<std::endl;
            if (!dessous && q > 60) {
                defs.push_back("EN_DESSOUS");
                dessous = true;
            }
            enDessous++;
        }
        else if (t == "NE_REPRODUIT_PAS") {
            q = c1 + c2 + c3 + c4;
            qt += q;
            if (q > 60 && !vous) {
                defs.push_back("CHEZ_VOUS");
                vous = true;
            }
            std::string ot = name + " CHEZ_VOUS 1 ";
            ot += std::to_string(q);
            output.push_back(ot);
            std::cout << name << " CHEZ_VOUS 4 " << q <<std::endl;
            chezVous++;
        }
    }
    
    for (auto& r : output) {
        std::cout << r << std::endl;
    }
    std::cout << "CHEZ_VOUS " << chezVous << std::endl;
    std::cout << "EN_DESSOUS " << enDessous << std::endl;
    std::cout << "MINUTES " << qt << std::endl;
    if (defs.empty()) {
        std::cout << "PLUS_D_UNE_HEURE AUCUN" << std::endl;
    }
    else {
        std::cout << "PLUS_D_UNE_HEURE ";
        for (int i = 0; i < defs.size() - 1; i++) {
            std::cout << defs[i] << " ";
        }
        std::cout << defs[defs.size() - 1] << std::endl;
    }

    return 0;
}