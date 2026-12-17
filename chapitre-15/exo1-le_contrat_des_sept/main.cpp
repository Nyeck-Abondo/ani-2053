#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <unordered_set>
#include <algorithm>

struct Property {
    std::string format;
    std::string name;
    std::string state;

    friend std::istream& operator>> (std::istream& is, Property& p) {
        return is >> p.format >> p.name >> p.state;
    }
};

int main() {
    std::string line;
    std::vector<Property> props;
    std::vector<std::string> response;
    std::vector<std::string> docs;
    bool isFound = false;
    int n, k;
    //metriques
    int p = 0, d = 0, r = 0, m = 0;

    std::cin >> n;
    std::cin.ignore();
    for (int i = 0; i < n; i++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        Property pr;
        iss >> pr;
        props.push_back(pr);
    }

    std::cin >> k;
    std::cin.ignore();
    for (int i = 0; i < k; i++) {
        std::getline(std::cin, line);
        std::string fmt, pr;
        std::istringstream iss(line);
        iss >> fmt >> pr;
        for (int j = 0; j < props.size(); j++) {
            if (props[j].format == fmt && props[j].name == pr) {
                if (props[j].state == "LU") {
                    std::string msg = props[j].format + " " + pr + " " + "PORTE";
                    response.push_back(msg);
                    p++;
                }
                else if (props[j].state == "FORMAT_NON") {
                    std::string msg = props[j].format + " " + pr + " " + "PERDU_DEFINITIF";
                    response.push_back(msg);
                    d++;
                }
                else if (props[j].state == "CHARGEUR_NON") {
                    std::string msg = props[j].format + " " + pr + " " + "PERDU_REVISABLE";
                    response.push_back(msg);
                    r++;
                }
                isFound = true;
            }
        }
        if (!isFound) {
            std::string msg = fmt + " " + pr + " " + "MUET";
            response.push_back(msg);
            m++;
            docs.push_back(fmt);
        }
        isFound = false;
    }

    //suppression des doublons sans reorganisation du tableau de formats
    //a documenter
    std::unordered_set<std::string> viewed;
    docs.erase(
    std::remove_if(docs.begin(), docs.end(),[&] (const std::string& s) {
        return !viewed.insert(s).second;
    }),
    docs.end()
);

    for (auto& reps : response) {
        std::cout << reps << std::endl;
    }

    std::cout << "PORTEES " << p << std::endl;
    std::cout << "DEFINITIVES " << d << std::endl;
    std::cout << "REVISABLES " << r << std::endl;
    std::cout << "MUETTES " << m << std::endl;
    std::cout << "A_DOCUMENTER";
    if (docs.empty()) {
        std::cout << " AUCUN" << std::endl;
    }
    else {
        for (auto& q : docs) {
            std::cout << " " << q;
        }
        std::cout << std::endl;
    }
    return 0;
}