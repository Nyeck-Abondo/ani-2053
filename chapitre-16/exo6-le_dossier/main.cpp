#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>

struct Fichier {
    std::string chemin;
    int lignes = 0;
};

int main() {
    std::vector<Fichier> allF;
    std::vector<std::string> besoins, absents, sources;
    int n = 0, m = 0;

    std::cin >> n;
    for (int i = 0; i < n; i++) {
        Fichier f;
        std::cin >> f.chemin >> f.lignes;
        allF.push_back(f);
    }
    std::cin >> m;
    for (int i = 0; i < m; i++) {
        std::string b;
        std::cin >> b;
        besoins.push_back(b);
    }

    auto finit = [] (const std::string& s, const std::string& ext) {
        return s.size() >= ext.size() && s.compare(s.size() - ext.size(), ext.size(), ext) == 0;
    };
    auto cherche = [&] (const std::string& nom) {
        return std::find_if(allF.begin(), allF.end(), [&] (Fichier& d) {
            return d.chemin == nom;
        });
    };

    std::string programme = "MANQUE";
    bool progOk = false;
    auto p = std::find_if(allF.begin(), allF.end(), [&] (Fichier& d) {
        return d.chemin.find('/') == std::string::npos && finit(d.chemin, ".exe");
    });
    if (p != allF.end()) {
        std::string bas = p->chemin;
        for (auto& c : bas) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (p->chemin == "a.exe" || bas.find("debug") != std::string::npos) {
            programme = "DOUTEUX " + p->chemin;
        }
        else {
            programme = "OK " + p->chemin;
            progOk = true;
        }
    }

    for (auto& b : besoins) {
        if (cherche(b) == allF.end()) absents.push_back(b);
    }

    bool exemple = std::any_of(allF.begin(), allF.end(), [] (Fichier& d) {
        return d.chemin.size() > 9 && d.chemin.compare(0, 9, "exemples/") == 0;
    });

    std::string mode = "MANQUE";
    auto l = cherche("LISEZMOI.txt");
    if (l != allF.end() && l->lignes > 0) {
        mode = l->lignes > 11 ? "TROP_LONG" : "OK";
    }

    auto rempli = [&] (const std::string& nom) {
        auto it = cherche(nom);
        return it != allF.end() && it->lignes > 0;
    };
    bool manques = rempli("MANQUES.txt");
    bool contact = rempli("CONTACT.txt");

    for (auto& d : allF) {
        bool code = finit(d.chemin, ".cpp") || finit(d.chemin, ".h")
            || finit(d.chemin, ".hpp") || finit(d.chemin, ".inl");
        bool dansSrc = ("/" + d.chemin).find("/src/") != std::string::npos;
        if (code || dansSrc) sources.push_back(d.chemin);
    }

    std::cout << "PROGRAMME " << programme << std::endl;
    std::cout << "BESOINS " << (absents.empty() ? "OK" : "MANQUE");
    for (auto& a : absents) std::cout << " " << a;
    std::cout << std::endl;
    std::cout << "EXEMPLE " << (exemple ? "OK" : "MANQUE") << std::endl;
    std::cout << "MODE_D_EMPLOI " << mode << std::endl;
    std::cout << "MANQUES " << (manques ? "OK" : "MANQUE") << std::endl;
    std::cout << "CONTACT " << (contact ? "OK" : "MANQUE") << std::endl;
    std::cout << "SOURCES " << sources.size() << std::endl;
    std::cout << "A_RETIRER";
    if (sources.empty()) std::cout << " AUCUN";
    for (auto& s : sources) std::cout << " " << s;
    std::cout << std::endl;

    bool livrable = progOk && absents.empty() && exemple && mode == "OK"
        && manques && contact && sources.empty();
    std::cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << std::endl;
    return 0;
}
