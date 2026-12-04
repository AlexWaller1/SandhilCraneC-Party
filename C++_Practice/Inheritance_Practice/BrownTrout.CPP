#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <ctime>
#include <print>
#include <set>

struct OneWayNode {
    int val;
    OneWayNode *next;
};

struct TwoWayNode {
    std::string name;
    TwoWayNode *next;
    TwoWayNode *prev;
};

int main () {

    std::string crash_bandicoot = "Crash Bandicoot";
    std::string neo_cortex = "Neo Cortex";
    std::string dingodile = "Dingodile";
    std::string coco_bandicoot = "Coco Bandicoot";
    std::string tiny_tiger = "Tiny Tiger";
    std::string ripper_roo = "Ripper Roo";
    std::string spyro = "Spyro";
    std::string n_ginn = "N. Ginn";
    std::string n_trance = "N. Trance";

    std::cout << "BrownTrout.CPP" << std::endl;
    // Crash Bandicoot
    std::cout << crash_bandicoot << std::endl;
    // Neo Cortex
    std::cout << neo_cortex << std::endl;
    // Dingodile
    std::cout << dingodile << std::endl;
    // Coco Bandicoot
    std::cout << coco_bandicoot << std::endl;

    std::vector<std::string> crash_vector = {
        crash_bandicoot,
        neo_cortex,
        dingodile,
        coco_bandicoot,
        tiny_tiger,
        ripper_roo,
        spyro,
        n_ginn,
        n_trance,
    };

    // 9
    std::cout << crash_vector.size() << std::endl;

    return 37;
}