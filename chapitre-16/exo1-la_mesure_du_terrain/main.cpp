#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <algorithm>
#include <set>
#include <cmath>

struct Header {
    std::string nom, lieu;
    int lines;
    int avec;
    std::vector<std::string> inc;
    bool included = false;
};

int main() {
    int n, m;
    int total = 0, entre = 0, cache = 0, part = 0;
    std::string line;
    std::vector<Header> allH;
    std::cin >> n;
    std::cin.ignore();
    for (int i = 0; i < n; i++) {
        std::getline(std::cin, line);
        Header h;
        std::istringstream is(line);
        is >> h.nom >> h.lieu >> h.lines;
        allH.push_back(h);
    }
    std::cin >> m;
    std::cin.ignore();
    for (int i = 0; i < m; i++) {
        std::getline(std::cin, line);
        std::istringstream is(line);
        std::string name;
        is >> name;
        auto it = std::find_if(allH.begin(), allH.end(), [&] (Header& s) {
            return s.nom == name;
        });
        std::string in;
        is >> in;
        if (it != allH.end()) {
            it->inc.push_back(in);
        }
    }
    std::vector<Header> notIncluded;

    for (int j = 0; j < allH.size(); j++) {
        for (int k = 0; k < allH.size(); k++) {
            auto it = std::find_if(allH[k].inc.begin(), allH[k].inc.end(), [&] (std::string& s) {
                return allH[j].nom == s;
            });
            if (it != allH[k].inc.end()) {
                allH[j].included = true;
                break;
            }
        }
        if (!allH[j].included) {
            allH[j].avec = allH[j].lines;
            notIncluded.push_back(allH[j]);   
        }
    }


    //calcul du avec
    std::set<std::string> vu;
    auto calcAvec = [&] (auto&& self, Header& h) -> int {
        if (!vu.insert(h.nom).second) return 0;
        int a = h.lines;
        for (int i = 0; i < h.inc.size(); i++) {
            auto it = std::find_if(allH.begin(), allH.end(), [&] (Header& p) {
                return h.inc[i] == p.nom;
            });
            if (it != allH.end()) {
                a += self(self, *it);
            }
        }
        return a;
    };

    for (auto& inh: notIncluded) {
        vu.clear();
        inh.avec = calcAvec(calcAvec, inh);
        std::cout << inh.nom << " SEUL " << inh.lines << " AVEC " << inh.avec << std::endl;
    }
    //Total
    for (auto& h : allH) {
        total += h.lines;
    }

    std::vector<std::pair<std::string, int>> lieux;
    for (auto& h : allH) {
        auto it = std::find_if(lieux.begin(), lieux.end(), [&] (std::pair<std::string, int>& l) {
            return l.first == h.lieu;
        });
        if (it != lieux.end()) {
            it->second += h.lines;
        } else {
            lieux.push_back({h.lieu, h.lines});
        }
    }
    for (auto& l : lieux) {
        std::cout << "LIEU " << l.first << " " << l.second << std::endl;
    }

    int max;
    std::string compar;
    if (notIncluded.empty()) {
        compar = "AUCUN";
    } else {
        max = notIncluded[0].avec;
        compar = notIncluded[0].nom;
        for (auto& inh: notIncluded) {
            entre += inh.lines;
            if (max < inh.avec) {
                max = inh.avec;
                compar = inh.nom;
            }
        }
        part = (total > 0) ? 100LL * max / total : 0;
    }

    cache = total - entre;
    std::cout << "TOTAL " << total << std::endl;
    std::cout << "ENTREES " << entre << std::endl;
    std::cout << "CACHEES " << cache << std::endl;
    std::cout << "COMMENCER_PAR " << compar << std::endl;
    std::cout << "PART " << part << std::endl;

    return 0;
}