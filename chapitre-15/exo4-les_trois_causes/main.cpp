#include <iostream>
#include <vector>
#include <string>
#include <sstream>

int main() {
    std::string r1, r2, r3;
    std::string prop;
    std::string line;
    std::vector<std::string> response;
    int n;
    //metriques
    int q = 0, a = 0, b = 0, c = 0, d = 0, e = 0, h = 0;

    std::cin >> n;
    std::cin.ignore();
    for (int  i = 0; i < n; i++) {
        std::getline(std::cin, line);
        std::istringstream is(line);
        is >> prop >> r1;

        std::string msg = prop;
        if (r1 == "NON") {
            msg += " FORMAT CHANGER_DE_FORMAT ";
            msg += std::to_string(1);
            q++;
            a++;
            response.push_back(msg);
            continue;
        }
        else if (r1 == "?") {
            msg += " A_VERIFIER LIRE_LA_NORME ";
            msg += std::to_string(1);
            q++;
            e++;
            response.push_back(msg);
            continue;
        }
        else if (r1 == "OUI") {
            is >> r2;
            if (r2 == "NON") {
                msg += " EXPORTATEUR PARLER_A_L_ARTISTE ";
                msg += std::to_string(2);
                q += 2;
                b++;
                response.push_back(msg);
                continue;
            }
            else if (r2 == "?") {
                msg += " A_VERIFIER OUVRIR_LES_OCTETS ";
                msg += std::to_string(2);
                q += 2;
                e++;
                response.push_back(msg);
                continue;
            }
            else if (r2 == "OUI"){
                is >> r3;
                if (r3 == "NON") {
                    msg += " CHARGEUR CORRIGER_LE_CHARGEUR ";
                    msg += std::to_string(3);
                    q += 3;
                    c++;
                    response.push_back(msg);
                }
                else if (r3 == "?") {
                    msg += " A_VERIFIER LIRE_LE_CHARGEUR ";
                    msg += std::to_string(3);
                    q += 3;
                    e++;
                    response.push_back(msg);
                }
                else if (r3 == "OUI") {
                    msg += " INEXPLIQUE CHERCHER_AILLEURS ";
                    msg += std::to_string(3);
                    q += 3;
                    d++;
                    response.push_back(msg);
                }
            }
        }
    }
    
    for (auto& r : response) {
        std::cout << r << std::endl;
    }
    
    h = a + b;
    std::cout << "FORMAT " << a << std::endl;
    std::cout << "EXPORTATEUR " << b << std::endl;
    std::cout << "CHARGEUR " << c << std::endl;
    std::cout << "INEXPLIQUE " << d << std::endl;
    std::cout << "A_VERIFIER " << e << std::endl;
    std::cout << "QUESTIONS " << q << std::endl;
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << h << std::endl;
    
    return 0;
}