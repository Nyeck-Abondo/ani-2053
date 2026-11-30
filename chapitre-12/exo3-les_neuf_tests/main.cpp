#include <iostream>
#include <string>
#include <sstream>
#include <functional>
#include <vector>

bool Test1 (std::function<bool(int)> tick) {
    for (int i = 0; i < 3600; i++) {
        if (tick(1)) {
            return false;
        }
    }
    return true;
}

bool Test2 (std::function<void()> touch, std::function<bool(int)> tick) {
    touch();
    for (int i = 0; i < 59; i++) {
        if (tick(1)) {
            return false;
        }
    }
    return true;
}

bool Test3 (std::function<bool(int)> tick) {
    if (tick(1)) {
        return true;
    }
    return false;
}

bool Test4 (std::function<void()> touch, std::function<void()> save, std::function<bool(int)> tick) {
    touch();
    for (int i = 0; i < 60; i++) {
        tick(1);
    }
    save();
    for (int i = 0; i < 120; i++) {
        if (tick(1)) {
            return false;
        }
    }
    return true;
}

bool Test5 (std::function<void()> touch, std::function<bool(int)> tick) {
    touch();
    if (tick(0))
        return true;
    return false;
}

bool Test6 (std::function<void()> touch, std::function<void()> save, std::function<bool(int)> tick) {
    touch();
    save();
    for (int i = 0; i < 100; i++) {
        if (tick(1)) {
            return false;
        }
    }
    return true;
}

bool Test7 (std::function<std::string(std::string)> secour) {
    std::string val = secour("D:/planches/personnages.nkref");
    if (val != "D:/planches/personnages.nkref")
        return true;
    return false;
}

bool Test8 (std::function<std::string(std::string)> secour) {
    std::string path = "D:/planches/personnages.nkref";
    std::string val = secour(path);
    if (val.rfind(path, 0) == 0)
        return true;
    return false;
}

bool Test9 (std::function<std::string(std::string)> secour) {
    std::string val = secour("");
    if (val.empty())
        return false;
    return true;
}

int main() {
    int I = 0, E = 0;
    int detectes = 0, nonDetectes = 0;
    bool change = false, lostOne = false;
    std::string line, name, angleMort = "";
    std::vector<int> lost;

    auto Init = [&] () {
        I = 0;
        E = 0;
        change = false;
    };

    auto TestAll = [&] (std::function<void()> Touch, std::function<void()> Saved, std::function<bool(int)> Tick, std::function<std::string(std::string)> Secours) {
        lost.clear();
        lostOne = false;
        Init();
        I = 60;
        if (!Test1(Tick)) {
            lostOne = true;
            lost.push_back(1);
        }
        Init();
        I = 60;
        if (!Test2(Touch, Tick)) {
            lostOne = true;
            lost.push_back(2);
        }
        if (!Test3(Tick)) {
            lostOne = true;
            lost.push_back(3);
        }
        Init();
        I = 60;
        if (!Test4(Touch, Saved, Tick)) {
            lostOne = true;
            lost.push_back(4);
        }
        if (!Test5(Touch, Tick)) {
            lostOne = true;
            lost.push_back(5);
        }
        Init();
        I = 10;
        if (!Test6(Touch, Saved, Tick)) {
            lostOne = true;
            lost.push_back(6);
        }
        if (!Test7(Secours)) {
            lostOne = true;
            lost.push_back(7);
        }
        if (!Test8(Secours)) {
            lostOne = true;
            lost.push_back(8);
        }
        if (!Test9(Secours)) {
            lostOne = true;
            lost.push_back(9);
        }
    };

    auto Rapport = [&] (bool faute) {
        if (lostOne) {
            std::cout << name << " ECHOUE";
            for (auto& e : lost) {
                std::cout << " " << e;
            }
            std::cout << std::endl;
        }
        else {
            std::cout << name << " PASSE" << std::endl;
        }
        if (faute) {
            if (lostOne) {
                detectes++;
            }
            else {
                nonDetectes++;
                angleMort += " " + name;
            }
        }
    };

    while (std::getline(std::cin, line)) {
        std::string element;
        std::istringstream is(line);
        is >> name;
        while (is >> element) {
            if (element == "AUCUN") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(false);
            }
            else if (element == "SANS_SALETE") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "DEPUIS_MODIF") {
                auto Touch = [&] () {
                    change = true;
                    E = 0;
                };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "SAVED_GARDE_TEMPS") {
                auto Touch = [&] () {
                    change = true;
                };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "SAVED_GARDE_SALETE") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "STRICT") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E > I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "ZERO_IGNORE") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d <= 0)
                        return false;
                    E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "NEGATIF_COMPTE") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "planche-sans-nom.nkref.auto";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "SECOURS_EST_DOC") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    return doc;
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "SECOURS_FIXE") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    return "secours.nkref.auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
            else if (element == "SANS_NOM_VIDE") {
                auto Touch = [&] () { change = true; };
                auto Tick = [&] (int d) ->bool {
                    if (d > 0)
                        E += d;
                    if (change && E >= I) {
                        return true;
                    }
                    return false;
                };
                auto Saved = [&] () {
                    change = false;
                    E = 0;
                };
                auto Secours = [&] (std::string doc) ->std::string {
                    if (doc.empty())
                        return "";
                    return doc + ".auto";
                };

                TestAll(Touch, Saved, Tick, Secours);
                Rapport(true);
            }
        }
    }

    std::cout << "DETECTES " << detectes << std::endl;
    std::cout << "NON_DETECTES " << nonDetectes << std::endl;
    std::cout << "ANGLE_MORT" << (angleMort.empty() ? " AUCUN" : angleMort) << std::endl;

    return 0;
}