#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

int main() {
    int x, y, z, u, v;
    int s = 0, uv = 0, n = 0, f = 0, k = 0;
    bool uvUsed = false;
    std::string line, type;
    std::vector<std::string> names;

    while(std::getline(std::cin, line)) {
        std::istringstream is(line);
        is >> type;
        if (type == "v") {
            is >> x >> y >> z;
            s++;
        }
        else if (type == "vt") {
            is >> u >> v;
            uv++;
        }
        else if (type == "vn") {
            is >> x >> y >> z;
            n++;
        }
        else if (type == "o") {
            std::string m;
            is >> m;
            names.push_back(m);
        }
        else if (type == "f") {
            f++;
            std::string g;
            int coins = 0;
            while (is >> g) {
                coins++;
                if (g.size() != 4) {
                    for (int i = 0; i < g.size(); i++) {
                        if (g[i] == '/') {
                            g[i] = ' ';
                        }
                    }
                    int c = 0;
                    std::istringstream iss(g);
                    int k;
                    while (iss >> k) {
                        if (c == 1 && k <= uv) {
                            uvUsed = true;
                        }
                        c++;
                    }
                }
            }
            k += coins - 2;
        }
    }

    std::cout << "SOMMETS " << s << std::endl;
    std::cout << "UV " << uv << std::endl;
    std::cout << "NORMALES " << n << std::endl;
    std::cout << "FACES " << f << std::endl;
    std::cout << "TRIANGLES " << k << std::endl;
    std::cout << "UV_UTILISEES " << (uvUsed ? "OUI" : "NON") << std::endl;
    std::cout << "OBJETS " << names.size();
    if (!names.empty()) {
        for (auto& n : names) {
            std::cout << " " << n;
        }
    }
    std::cout << std::endl;

    return 0;
}