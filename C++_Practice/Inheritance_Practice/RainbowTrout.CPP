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

struct OneWayNode
{
    int data;
    OneWayNode *next;
    OneWayNode() : data(0), next(nullptr) {};
    OneWayNode(int data) : data(data), next(nullptr) {};
    OneWayNode(int data, OneWayNode *next) : data(data), next(next) {};
};

struct TwoWayNode
{
    static int counter;
    int id;
    std::string name;
    TwoWayNode *next;
    TwoWayNode *prev;
    TwoWayNode() : name("no name yet"), next(nullptr), prev(nullptr) {
        counter++;
        this->id = counter;
    };
    TwoWayNode(std::string name) : name(name), next(nullptr), prev(nullptr) {
        counter++;
        this->id = counter;
    };
    TwoWayNode(std::string name, TwoWayNode *next) : name(name), next(next), prev(nullptr) {
        counter++;
        this->id = counter;
    };
    TwoWayNode(std::string name, TwoWayNode *next, TwoWayNode *prev) :  name(name), prev(prev), next(next) {
        counter++;
        this->id = counter;
    };
};

int TwoWayNode::counter = 0;

void printNumbersRecursion(int num)
{
    if (num == 0)
    {
        return;
    }

    std::cout << num << std::endl;

    printNumbersRecursion(num - 1);
};

OneWayNode *reverseSum(OneWayNode l1, OneWayNode l2) {};

int main()
{

    std::string rainbow_trout_cpp = "RainbowTrout.CPP";

    // RainbowTrout.CPP
    std::cout << rainbow_trout_cpp << std::endl;

    std::string rainbow_trout = "Rainbow Trout";
    std::string brown_trout = "Brown Trout";
    std::string goldeye = "Goldeye";
    std::string sucker = "Sucker";
    std::string paddlefish = "Paddlefish";
    std::string whitefish = "Whitefish";

    /*
        the '[6]' at the end essentially makes this a C-style array
        and a pointer, so it's functions and elements need to be
        accessed like a reference rather than a direct object,
        so we use the '->' instead of the '.' for access
    */
    std::vector<std::string> bighornRiver[6] = {};

    // '.' used for direct object
    // '->' used for pointer to object
    // also noting that in this case it is pushing into the 
    // first vector element of the array since we aren't specifying
    // that can be tricky, so just noting that
    bighornRiver->push_back(rainbow_trout);
    bighornRiver->push_back(brown_trout);
    bighornRiver->push_back(goldeye);
    bighornRiver->push_back(sucker);
    bighornRiver->push_back(paddlefish);
    bighornRiver->push_back(whitefish);
    bighornRiver->push_back("Otter");

    // 7
    std::cout << bighornRiver->size() << std::endl;
    // Rainbow Trout
    std::cout << bighornRiver->at(0) << std::endl;

    std::vector<std::string> bighornRiver2 = {};
    bighornRiver2.push_back(rainbow_trout);
    bighornRiver2.push_back(brown_trout);
    bighornRiver2.push_back(goldeye);

    /*
        5
        4
        3
        2
        1
    */
    printNumbersRecursion(5);
    // instantiated on the stack
    std::string lisbeth_salander = "Lisbeth Salander";

    std::cout << lisbeth_salander << std::endl;

    // instantiated on the heap
    TwoWayNode *sasha_calle = new TwoWayNode("Sasha Calle");
    // instantiated on the heap
    TwoWayNode *sky_ferreira = new TwoWayNode("Sky Ferreira");
    // instantiated on the heap
    TwoWayNode *victoria_justice = new TwoWayNode("Victoria Justice");
    // instantiated on the heap
    TwoWayNode *noomi_rapace = new TwoWayNode("Noomi Rapace");
    // instantiated on the heap
    TwoWayNode *jessica_henwick = new TwoWayNode("Jessica Henwick");
    // instantiated on the heap
    TwoWayNode *mary_elizabeth_winstead = new TwoWayNode("Mary Elizabeth Winstead");






    
    // '->' is used to access attribute when we are accessing a reference
    // 1
    std::cout << sasha_calle->id << std::endl;
    // Sasha Calle
    std::cout << sasha_calle->name << std::endl;
    // 2
    std::cout << sky_ferreira->id << std::endl;
    // Sky Ferreira
    std::cout << sky_ferreira->name << std::endl;
    // 3
    std::cout << victoria_justice->id << std::endl;
    // Victoria Justice
    std::cout << victoria_justice->name << std::endl;
    // 4
    std::cout << noomi_rapace->id << std::endl;
    // Noomi Rapace
    std::cout << noomi_rapace->name << std::endl;
    // 5
    std::cout << jessica_henwick->id << std::endl;
    // Jessica Henwick
    std::cout << jessica_henwick->name << std::endl;
    // 6
    std::cout << mary_elizabeth_winstead->id << std::endl;
    // Mary Elizabeth Winstead
    std::cout << mary_elizabeth_winstead->name << std::endl;

    sasha_calle->next = sky_ferreira;
    sasha_calle->prev = mary_elizabeth_winstead;

    sky_ferreira->next = victoria_justice;
    sky_ferreira->prev = sasha_calle;

    victoria_justice->next = noomi_rapace;
    victoria_justice->prev = sky_ferreira;

    noomi_rapace->next = jessica_henwick;
    noomi_rapace->prev = victoria_justice;

    jessica_henwick->next = mary_elizabeth_winstead;
    jessica_henwick->prev = noomi_rapace;

    mary_elizabeth_winstead->next = sasha_calle;
    mary_elizabeth_winstead->prev = jessica_henwick;

    std::cout << "================================================" << std::endl;
    std::cout << "================================================" << std::endl;
    
    // 1
    std::cout << sasha_calle->id << std::endl;
    // Sasha Calle
    std::cout << sasha_calle->name << std::endl;
    // 2
    std::cout << sasha_calle->next->id << std::endl;
    // Sky Ferreira
    std::cout << sasha_calle->next->name << std::endl;
    // 6
    std::cout << sasha_calle->prev->id << std::endl;
    // Mary Elizabeth Winstead
    std::cout << sasha_calle->prev->name << std::endl;
    // 2
    std::cout << sky_ferreira->id << std::endl;
    // Sky Ferreira
    std::cout << sky_ferreira->name << std::endl;
    // 3
    std::cout << sky_ferreira->next->id << std::endl;
    // Victoria Justice
    std::cout << sky_ferreira->next->name << std::endl;
    // 1
    std::cout << sky_ferreira->prev->id << std::endl;
    // Sasha Calle
    std::cout << sky_ferreira->prev->name << std::endl;
    // 3
    std::cout << victoria_justice->id << std::endl;
    // Victoria Justice
    std::cout << victoria_justice->name << std::endl;
    // 4
    std::cout << victoria_justice->next->id << std::endl;
    // Noomi Rapace
    std::cout << victoria_justice->next->name << std::endl;
    // 2
    std::cout << victoria_justice->prev->id << std::endl;
    // Sky Ferreira
    std::cout << victoria_justice->prev->name << std::endl;
    // 4
    std::cout << noomi_rapace->id << std::endl;
    // Noomi Rapace
    std::cout << noomi_rapace->name << std::endl;
    // 5
    std::cout << noomi_rapace->next->id << std::endl;
    // Jessica Henwick
    std::cout << noomi_rapace->next->name << std::endl;
    // 3
    std::cout << noomi_rapace->prev->id << std::endl;
    // Victoria Justice
    std::cout << noomi_rapace->prev->name<< std::endl;
    // 5
    std::cout << jessica_henwick->id << std::endl;
    // Jessica Henwick
    std::cout << jessica_henwick->name << std::endl;
    // 6
    std::cout << jessica_henwick->next->id << std::endl;
    // Mary Elizabeth Winstead
    std::cout << jessica_henwick->next->name << std::endl;
    // 4
    std::cout << jessica_henwick->prev->id << std::endl;
    // Noomi Rapace
    std::cout << jessica_henwick->prev->name << std::endl;
    // 6
    std::cout << mary_elizabeth_winstead->id << std::endl;
    // Mary Elizabeth Winstead
    std::cout << mary_elizabeth_winstead->name << std::endl;
    // 1
    std::cout << mary_elizabeth_winstead->next->id << std::endl;
    // Sasha Calle
    std::cout << mary_elizabeth_winstead->next->name << std::endl;
    // 5
    std::cout << mary_elizabeth_winstead->prev->id << std::endl;
    // Jessica Henwick
    std::cout << mary_elizabeth_winstead->prev->name << std::endl;

    std::cout << "===========================================================" << std::endl;
    std::cout << "==================================================" << std::endl;

    std::unordered_map<std::string, std::string> crash_map;
    crash_map["crash"] = "Crash Bandicoot";
    crash_map["spyro"] = "Spyro";
    crash_map["dingo"] = "Dingodile";
    crash_map["roo"] = "Ripper Roo";

    // 1 (true)
    std::cout << crash_map.contains("crash") << std::endl;
    // Crash Bandicoot
    std::cout << crash_map["crash"] << std::endl;
    // 1 (true)
    std::cout << crash_map.contains("spyro") << std::endl;
    // Spyro
    std::cout << crash_map["spyro"] << std::endl;
    // 0 (false)
    std::cout << crash_map.contains("Earthworm Jim") << std::endl;

    std::cout << "============================================" << std::endl;
    std::cout << "===================================================" << std::endl;

    int remainder_1 = 10 % 7;
    int remainder_2 = 27 % 4;
    int remainder_3 = 49 % 5;

    // 3
    std::cout << remainder_1 << std::endl;
    // 3
    std::cout << remainder_2 << std::endl;
    // 4
    std::cout << remainder_3 << std::endl;

    std::string crash_bandicoot = "Crash Bandicoot";
    std::string neo_cortex = "Neo Cortex";
    std::string coco_bandicoot = "Coco Bandicoot";
    std::string dingodile = "Dingodile";
    std::string tiny_tiger = "Tiny Tiger";
    std::string ripper_roo = "Ripper Roo";
    std::string n_ginn = "N. Ginn";
    std::string n_trance = "N. Trance";
    std::string crunch_bandicoot = "Crunch Bandicoot";
    std::string nitrous_oxide = "Nitrous Oxide";
    std::string spyro = "Spyro";

    std::vector<std::string> crash_vector = {};

    crash_vector.push_back(crash_bandicoot);
    crash_vector.push_back(neo_cortex);
    crash_vector.push_back(coco_bandicoot);
    crash_vector.push_back(dingodile);
    crash_vector.push_back(tiny_tiger);
    crash_vector.push_back(n_ginn);
    crash_vector.push_back(n_trance);
    crash_vector.push_back(crunch_bandicoot);
    crash_vector.push_back(nitrous_oxide);
    crash_vector.push_back(spyro);

    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    // crash_vector
    std::cout << "crash_vector" << std::endl;
    // 10
    std::cout << crash_vector.size() << std::endl;
    // Crash Bandicoot
    std::cout << crash_vector[0] << std::endl;
    // Neo Vortex
    std::cout << crash_vector[1] << std::endl;
    // Coco Bandicoot
    std::cout << crash_vector[2] << std::endl;
    // Dingodile
    std::cout << crash_vector[3] << std::endl;
    // Tiny Tiger
    std::cout << crash_vector[4] << std::endl;
    // N. Ginn
    std::cout << crash_vector[5] << std::endl;
    // N. Trance
    std::cout << crash_vector[6] << std::endl;
    // Crunch Bandicoot
    std::cout << crash_vector[7] << std::endl;
    // Nitrous Oxide
    std::cout << crash_vector[8] << std::endl;
    // Spyro
    std::cout << crash_vector[9] << std::endl;
    // 15
    std::cout << crash_bandicoot.size() << std::endl;

    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    TwoWayNode *crash_bandicoot_node = new TwoWayNode(crash_bandicoot);
    TwoWayNode *neo_cortex_node = new TwoWayNode(neo_cortex);
    TwoWayNode *coco_bandicoot_node = new TwoWayNode(coco_bandicoot);
    TwoWayNode *dingodile_node = new TwoWayNode(dingodile);
    TwoWayNode *tiny_tiger_node = new TwoWayNode(tiny_tiger);
    TwoWayNode *n_ginn_node = new TwoWayNode(n_ginn);
    TwoWayNode *n_trance_node = new TwoWayNode(n_trance);
    TwoWayNode *crunch_bandicoot_node = new TwoWayNode(crunch_bandicoot);
    TwoWayNode *nitrous_oxide_node = new TwoWayNode(nitrous_oxide);
    TwoWayNode *spyro_node = new TwoWayNode(spyro);

    crash_bandicoot_node->next = neo_cortex_node;
    
    neo_cortex_node->next = coco_bandicoot_node;
    neo_cortex_node->prev = crash_bandicoot_node;

    coco_bandicoot_node->next = dingodile_node;
    coco_bandicoot_node->prev = neo_cortex_node;

    dingodile_node->next = tiny_tiger_node;
    dingodile_node->prev = coco_bandicoot_node;

    tiny_tiger_node->next = n_ginn_node;
    tiny_tiger_node->prev = dingodile_node;

    n_ginn_node->next = n_trance_node;
    n_ginn_node->prev = tiny_tiger_node;

    n_trance_node->next = crunch_bandicoot_node;
    n_trance_node->prev = n_ginn_node;

    crunch_bandicoot_node->next = nitrous_oxide_node;
    crunch_bandicoot_node->prev = n_trance_node;

    nitrous_oxide_node->next = spyro_node;
    nitrous_oxide_node->prev = crunch_bandicoot_node;

    spyro_node->prev = nitrous_oxide_node;

    // 7
    std::cout << crash_bandicoot_node->id << std::endl;
    // Crash Bandicoot
    std::cout << crash_bandicoot_node->name << std::endl;
    // 8
    std::cout << crash_bandicoot_node->next->id << std::endl;
    // Neo Cortex
    std::cout << crash_bandicoot_node->next->name << std::endl;
    // 8
    std::cout << neo_cortex_node->id << std::endl;
    // Neo Cortex
    std::cout << neo_cortex_node->name << std::endl;
    // 9
    std::cout << neo_cortex_node->next->id << std::endl;
    // Coco Bandicoot
    std::cout << neo_cortex_node->next->name << std::endl;
    // 7
    std::cout << neo_cortex_node->prev->id << std::endl;
    // Crash Bandicoot
    std::cout << neo_cortex_node->prev->name << std::endl;
    // 9
    std::cout << coco_bandicoot_node->id << std::endl;
    // Coco Bandicoot
    std::cout << coco_bandicoot_node->name << std::endl;
    // 10
    std::cout << coco_bandicoot_node->next->id << std::endl;
    // Dingodile
    std::cout << coco_bandicoot_node->next->name << std::endl;
    // 8
    std::cout << coco_bandicoot_node->prev->id << std::endl;
    // Neo Cortex
    std::cout << coco_bandicoot_node->prev->name << std::endl;
    // 10
    std::cout << dingodile_node->id << std::endl;
    // Dingodile
    std::cout << dingodile_node->name << std::endl;

    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;
    
    int num_1 = 297;
    int num_2 = 342;

    // 639
    std::cout << num_1 + num_2 << std::endl;

    OneWayNode *node_int_1 = new OneWayNode(7);
    OneWayNode *node_int_2 = new OneWayNode(9);
    OneWayNode *node_int_3 = new OneWayNode(2);

    OneWayNode *node_int_4 = new OneWayNode(2);
    OneWayNode *node_int_5 = new OneWayNode(4);
    OneWayNode *node_int_6 = new OneWayNode(3);

    // 202400
    std::cout << __cplusplus << std::endl;


    // make sure heap data is deleted so there is no data leak
    delete sasha_calle;
    // make sure heap data is deleted so there is no data leak
    delete sky_ferreira;
    // make sure heap data is deleted so there is no data leak
    delete victoria_justice;
    // make sure heap data is deleted so there is no data leak
    delete noomi_rapace;
    // make sure heap data is deleted so there is no data leak
    delete jessica_henwick;
    // make sure heap data is deleted so there is no data leak
    delete mary_elizabeth_winstead;
    // make sure heap data is deleted so there is no data leak
    delete node_int_1;
    // make sure heap data is deleted so there is no data leak
    delete node_int_2;
    // make sure heap data is deleted so there is no data leak
    delete node_int_3;
    // make sure heap data is deleted so there is no data leak
    delete node_int_4;
    // make sure heap data is deleted so there is no data leak
    delete node_int_5;
    // make sure heap data is deleted so there is no data leak
    delete node_int_6;
    // make sure heap data is deleted so there is no data leak
    delete crash_bandicoot_node;
    // make sure heap data is deleted so there is no data leak
    delete neo_cortex_node;
    // make sure heap data is deleted so there is no data leak
    delete coco_bandicoot_node;
    // make sure heap data is deleted so there is no data leak
    delete dingodile_node;
    // make sure heap data is deleted so there is no data leak
    delete tiny_tiger_node;
    // make sure heap data is deleted so there is no data leak
    delete n_ginn_node;
    // make sure heap data is deleted so there is no data leak
    delete n_trance_node;
    // make sure heap data is deleted so there is no data leak
    delete crunch_bandicoot_node;
    // make sure heap data is deleted so there is no data leak
    delete nitrous_oxide_node;
    // make sure heap data is deleted so there is no data leak
    delete spyro_node;

    return 37;
}