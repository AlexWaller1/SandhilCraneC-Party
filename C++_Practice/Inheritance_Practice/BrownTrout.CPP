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
#include <memory>


struct OneWayNode {
    int val;
    OneWayNode *next;
    OneWayNode() {};
    OneWayNode(int val) : val(val) {}
};

struct TwoWayNode {
    std::string name;
    // look more into inline
    inline static int counter;
    int id;
    TwoWayNode *next;
    TwoWayNode *prev;
    TwoWayNode() : name("no current name"), next(nullptr), prev(nullptr) {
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
    TwoWayNode(std::string name, TwoWayNode *next, TwoWayNode *prev) : name(name), next(next), prev(prev) {
        counter++;
        this->id = counter;
    };
};

void printNumRecursion(int num) {
    if (num <= 0) {
        return;
    }

    std::cout << num << std::endl;
    printNumRecursion(num - 1);
};

// l1 = 345  l2 = 234
OneWayNode* reverseSum(OneWayNode *l1, OneWayNode *l2) {
    int remainder = 0;
    int sum = 0;
    OneWayNode *head = nullptr;
    OneWayNode *tail = nullptr;

    while (l1 != nullptr || l2 != nullptr || remainder != 0) {
        sum = remainder;

        if (l1 != nullptr) {
            sum += l1->val;
            l1 = l1->next;
        }

        if (l2 != nullptr) {
            sum += l2->val;
            l2 = l2->next;
        }

        OneWayNode *new_node = new OneWayNode(sum % 10);
        // auto new_node = std::make_unique<OneWayNode>(sum % 10);
        remainder = sum / 10;

        if (head == nullptr) {
            head = new_node;
            tail = new_node;
        }
        else {
            tail->next = new_node;
            tail = tail->next;
        }
        
    }
    return head;
};

OneWayNode* reverseLinkedList(OneWayNode *l1) {
    std::vector<int> nums_vec = {};
    OneWayNode *head = nullptr;
    OneWayNode *tail = nullptr;

    while (l1 != nullptr) {
      nums_vec.push_back(l1->val);
      l1 = l1->next;
    }

    int i = nums_vec.size() - 1;
    for (; i >= 0; i--) {
      OneWayNode *new_node = new OneWayNode(nums_vec[i]);
      if (head == nullptr) {
        head = new_node;
        tail = new_node;
      }
      else {
        tail->next = new_node;
        tail = tail->next;
      }
    }

    return head;
};

int stringToInteger(std::string &str) {
    int sign = 1;
    int max = 2147483647;
    int min = -2147483648;
    bool first_int = false;
    int returnInt = 1;

    int j = 0;
    for (; j < str.size(); j++) {
        int ascii_val = str.at(j) - '0';
        if ((first_int == true) && (ascii_val >= 0) && (ascii_val <= 9)) {
            if ((returnInt > (max - ascii_val) / 10)) {
                returnInt = max;
                break;
            }
            else if ((returnInt < (min + ascii_val) / 10)) {
                returnInt = min;
                break;
            }
            else {
                returnInt = returnInt * 10 + (ascii_val);
            }
        }
        if (first_int == false && str.at(j) == '-') {
            sign = -1;
        }
        if ((first_int == false) && (ascii_val >= 0) && (ascii_val <= 9)) {
            first_int = true;
            returnInt = ascii_val * sign;
        }
        if ((first_int == true) && (ascii_val < 0) || (ascii_val > 9)) {
            break;
        }
        if (str.at(j) != ' ' && str.at(j) != '+' && str.at(j) != '-' && (ascii_val < 0 || ascii_val > 9)) {
            break;
        }
        
    }

    if (first_int == false) {
        return 0;
    }

    if (returnInt == min) {
        return min;
    }

    if (returnInt == max) {
        return max;
    }


    return sign * returnInt;
};

// passed the tests on LeetCode
int stringToIntegerClone(std::string &str) {
    if (str == "" || str == " ") return 0;

    int sign = 1;
    int max = 2147483647;
    int min = -2147483648;
    bool first_int = false;
    long tempLong = 1;
    bool has_sign = false;

    int j = 0;
    // loop to deal with whitespace
    while (str.at(j) == ' ') {
        if (j == str.size() - 1) {
            break;
        }
        j++;
    };

    // loop to deal with signs
    while (str.at(j) == '+' || str.at(j) == '-') {
        if (has_sign == true) {
            return 0;
        }
        if (str.at(j) == '+' || str.at(j) == '-') {
            has_sign = true;
            if (str.at(j) == '-') {
                sign = -1;
            }
        };
        if (j == str.size() - 1) {
            break;
        };
        j++;
    };
    
    // loop for the rest
    for (; j < str.size(); j++) {
        int ascii_val = str.at(j) - '0';
        if (ascii_val < 0 || ascii_val > 9) {
            if (first_int == false) {
                return 0;
            }
            else {
                break;
            }
        }
        if ((first_int == true) && (ascii_val >= 0) && (ascii_val <= 9)) {
            if ((tempLong * sign) > (max - ascii_val) / 10) {
                return max;
            }
            else if ((tempLong * sign) < (min + ascii_val) / 10) {
                return min;
            }
            else {
                tempLong = tempLong * 10 + ascii_val;
            }
        }
        if ((first_int == false) && (ascii_val >= 0) && (ascii_val <= 9)) {
            first_int = true;
            tempLong = ascii_val;
        }   
    };

    int returnInt = tempLong * sign;

    return returnInt;
};

std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string> &strs) {
    std::unordered_map<std::string, std::vector<std::string>> sorted_strings;
    std::vector<std::vector<std::string>> return_vec = {};

    int i = 0;
    for (; i < strs.size(); i++) {
        std::string temp = strs[i];
        std::sort(temp.begin(), temp.end());
        
        if (sorted_strings.contains(temp)) {
            sorted_strings[temp].push_back(strs[i]);
        }
        else {
            sorted_strings[temp] = { strs[i] };
        }
    }

    
    for (const auto &[key, val] : sorted_strings) {
        return_vec.push_back(val);
    }

    return return_vec;
}

std::vector<int> topKElements(std::vector<int> &nums, int k) {
    std::unordered_map<int, int> nums_map;
    std::vector<int> rt_vec = {};
    std::vector<int> keys = {};
    // nums: { 1, 2, 1, 2, 1, 2, 3, 1, 3, 2 }
    int i = 0;
    for (; i < nums.size(); i++) {
        if (nums_map.contains(nums[i])) {
            int new_val = nums_map.at(nums[i]);
            new_val++;
            nums_map[nums[i]] = new_val;
        }
        else {
            nums_map[nums[i]] = 1;
        }
    }
    // nums_map: { 1: 4, 2: 4, 3: 2 }

    std::unordered_map<int, std::vector<int>> nums_map_inverse;

    for (const auto &[key, val] : nums_map) {
        if (nums_map_inverse.contains(val)) {
            nums_map_inverse[val].push_back(key);
        }
        else {
            nums_map_inverse[val] = { key };
            keys.push_back(val);
        }   
    }

    // nums_map_inverse: { 4: { 1, 2 }, 2: { 3 } }

    std::sort(keys.begin(), keys.end());
    // keys: { 2, 4 }
    int j = keys.size() - 1;
    int a = 0 ;
    for (; a < k; a++) {
        int u = 0;
        for (; u < nums_map_inverse[keys[j]].size(); u++) {
            rt_vec.push_back(nums_map_inverse[keys[j]][u]);
            if (rt_vec.size() == k) {
                break;
            }
        }
        if (rt_vec.size() == k) {
            break;
        }
        j--;
    }

    return rt_vec;
}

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
    // Crash Bandicoot
    std::cout << crash_vector[0] << std::endl;
    // Neo Cortex
    std::cout << crash_vector[1] << std::endl;
    // Dingodile
    std::cout << crash_vector[2] << std::endl;
    // Coco Bandicoot
    std::cout << crash_vector[3] << std::endl;
    // N. Trance
    std::cout << crash_vector[crash_vector.size() - 1] << std::endl;

    crash_vector.push_back("Earthworm Jim");

    // Earthworm Jim
    std::cout << crash_vector[crash_vector.size() - 1] << std::endl;

    std::string earthworm_jim = "Earthworm Jim";

    std::string *earthworm_pointer = &earthworm_jim;

    // Earthworm Jim
    std::cout << earthworm_jim << std::endl;
    // 0x16ba52490
    std::cout << earthworm_pointer << std::endl;

    *earthworm_pointer = "Earthworm Jim!";
    
    // Earthworm Jim!
    std::cout << earthworm_jim << std::endl;

    std::string spider_man = "Peter Parker";
    
    std::string *spider_clone = &spider_man;

    // Peter Parker
    std::cout << spider_man << std::endl;
    // 0x16b056470
    std::cout << spider_clone << std::endl;

    *spider_clone = "Ben Reilly";

    // Ben Reilly
    std::cout << spider_man << std::endl;
    // 0x16b056470
    std::cout << &spider_man << std::endl;
    // 0x16b056470
    std::cout << spider_clone << std::endl;

    std::string natalie_portman = "Natalie Portman";

    // Natalie Portman
    std::cout << natalie_portman << std::endl;
    // 0x16fb7e450
    std::cout << &natalie_portman << std::endl;

    // Declared on the heap
    TwoWayNode *sasha_calle_node = new TwoWayNode("Sasha Calle");
    TwoWayNode *sky_ferreira_node = new TwoWayNode("Sky Ferreira");
    TwoWayNode *addie_flynn_node = new TwoWayNode("Addie Flynn");
    TwoWayNode *noomie_rapace_node = new TwoWayNode("Noomie Rapace");
    TwoWayNode *jessica_henwick_node = new TwoWayNode("Jessica Henwick");
    TwoWayNode *maika_monroe_node = new TwoWayNode("Maika Monroe");
    TwoWayNode *anna_sawai_node = new TwoWayNode("Anna Sawai");
    TwoWayNode *victoria_justice_node = new TwoWayNode("Victoria Justice");

    sasha_calle_node->next = sky_ferreira_node;

    sky_ferreira_node->prev = sasha_calle_node;
    sky_ferreira_node->next = addie_flynn_node;

    addie_flynn_node->prev = sky_ferreira_node;
    addie_flynn_node->next = noomie_rapace_node;

    noomie_rapace_node->prev = addie_flynn_node;
    noomie_rapace_node->next = jessica_henwick_node;

    jessica_henwick_node->prev = noomie_rapace_node;
    jessica_henwick_node->next = maika_monroe_node;

    maika_monroe_node->prev = jessica_henwick_node;
    maika_monroe_node->next = anna_sawai_node;

    anna_sawai_node->prev = maika_monroe_node;
    anna_sawai_node->next = victoria_justice_node;

    victoria_justice_node->prev = anna_sawai_node;

    TwoWayNode *cool_girl_node = sasha_calle_node;

    // Sasha Calle
    std::cout << cool_girl_node->name << std::endl;
    // Sky Ferreira
    std::cout << cool_girl_node->next->name << std::endl;
    // Addie Flynn
    std::cout << cool_girl_node->next->next->name << std::endl;

    std::cout << "-------------------------------------------------" << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;

    while (cool_girl_node->next != nullptr) {
        // Sasha Calle
        // Sky Ferreira
        // Addie Flynn
        // Noomie Rapace
        // Jessica Henwick
        // Maika Monroe
        // Anna Sawai
        std::cout << cool_girl_node->name << std::endl;
        cool_girl_node = cool_girl_node->next;
        if (cool_girl_node->next == nullptr) {
            // Victoria Justice 
            std::cout << cool_girl_node->name << std::endl;
        }
    }

    std::cout << "------------------------------------------------" << std::endl;

    // Victoria Justice
    std::cout << cool_girl_node->name << std::endl;

    std::cout << "------------------------------------------------" << std::endl;

    while (cool_girl_node->prev != nullptr) {
        // Victoria Justice
        // Anna Sawai
        // Maika Monroe
        // Jessica Henwick
        // Noomie Rapace
        // Addie Flynn
        // Sky Ferreira 
        std::cout << cool_girl_node->name << std::endl;
        cool_girl_node = cool_girl_node->prev;
        if (cool_girl_node->prev == nullptr) {
            // Sasha Calle
            std::cout << cool_girl_node->name << std::endl;
        }
    }

    std::cout << "----------------------------------------------" << std::endl;
    std::cout << "----------------------------------------------" << std::endl;

    // Sasha Calle
    std::cout << cool_girl_node->name << std::endl;

    std::cout << "---------------------------------" << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    std::unordered_map<std::string, int> crash_bandicoot_map;
    crash_bandicoot_map["Crash Bandicoot"] = 37;
    crash_bandicoot_map["Spyro"] = 44;
    crash_bandicoot_map["Neo Cortex"] = 96;
    crash_bandicoot_map["Dingodile"] = 11;
    crash_bandicoot_map["N. Trance"] = 58;
    crash_bandicoot_map["Tiny Tiger"] = 62;

    // 37
    std::cout << crash_bandicoot_map["Crash Bandicoot"] << std::endl;
    // 44
    std::cout << crash_bandicoot_map["Spyro"] << std::endl;
    // 58
    std::cout << crash_bandicoot_map["N. Trance"] << std::endl;
    // 1 (true)
    std::cout << crash_bandicoot_map.contains("Crash Bandicoot") << std::endl;
    // 0 (false)
    std::cout << crash_bandicoot_map.contains("Earthworm Jim") << std::endl;

    std::unordered_map<std::string, int> banjo_kazooie_map;
    banjo_kazooie_map["Banjo"] = 101;
    banjo_kazooie_map["Kazooie"] = 102;

    crash_bandicoot_map.merge(banjo_kazooie_map);

    // 1 (true)
    std::cout << crash_bandicoot_map.contains("Banjo") << std::endl;
    // 1 (true)
    std::cout << crash_bandicoot_map.contains("Kazooie") << std::endl;
    // 101
    std::cout << crash_bandicoot_map["Banjo"] << std::endl;
    // 102
    std::cout << crash_bandicoot_map["Kazooie"] << std::endl;

    std::cout << "-----------------------------------------------" << std::endl;
    std::cout << "-----------------------------------------------" << std::endl;

    std::string banjo = "Banjo";
    std::string kazooie = "Kazooie";
    std::string ratchet = "Ratchet";
    std::string clank = "Clank";
    std::string rayman = "Rayman";
    std::string glover = "Glover";
    std::string viewtiful_joe = "Viewtiful Joe";
    std::string starfox = "Star Fox";
    std::string falco = "Falco";

    // Banjo-Kazooie
    std::cout << banjo << "-" << kazooie << std::endl;
    // Ratchet & Clank
    std::cout << ratchet << " & " << clank << std::endl;
    // Star Fox & Falco
    std::cout << starfox << " & " << falco << std::endl;

    std::vector<std::string> video_game_vector = {
        banjo,
        kazooie,
        ratchet,
        clank,
        rayman,
        glover,
        viewtiful_joe,
        starfox,
        falco,
    };

    // 9
    std::cout << video_game_vector.size() << std::endl;
    // Kazooie
    std::cout << video_game_vector.at(1) << std::endl;
    // 9
    std::cout << video_game_vector.capacity() << std::endl;

    std::cout << "----------------------------------" << std::endl;

    TwoWayNode *banjo_node = new TwoWayNode(banjo);
    TwoWayNode *kazooie_node = new TwoWayNode(kazooie);
    TwoWayNode *ratchet_node = new TwoWayNode(ratchet);
    TwoWayNode *clank_node = new TwoWayNode(clank);

    banjo_node->next = kazooie_node;

    kazooie_node->prev = banjo_node;
    kazooie_node->next = ratchet_node;

    ratchet_node->prev = kazooie_node;
    ratchet_node->next = clank_node;

    clank_node->prev = ratchet_node;

    TwoWayNode *head_video_game_node = banjo_node;

    while (head_video_game_node->next != nullptr) {
        // Banjo
        // Kazooie
        // Ratchet
        std::cout << head_video_game_node->name << std::endl;
        head_video_game_node = head_video_game_node->next;
        if (head_video_game_node->next == nullptr) {
            // Clank
            std::cout << head_video_game_node->name << std::endl;
        }
    }

    std::cout << "-------------------------------------------" << std::endl;
    // 9
    std::cout << banjo_node->id << std::endl;
    // 10
    std::cout << kazooie_node->id << std::endl;
    // 11
    std::cout << ratchet_node->id << std::endl;
    // 12
    std::cout << clank_node->id << std::endl;
    // 0x10499b620
    std::cout << head_video_game_node << std::endl;
    // Clank
    std::cout << head_video_game_node->name << std::endl;

    std::cout << "---------------------------------------------" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    while (head_video_game_node->prev != nullptr) {
        // Clank
        // Kazooie
        // Banjo
        std::cout << head_video_game_node->name << std::endl;
        head_video_game_node = head_video_game_node->prev;
        if (head_video_game_node->prev == nullptr) {
            // Banjo
            std::cout << head_video_game_node->name << std::endl;
        }
    }

    std::cout << "-----------------------------------------" << std::endl;
    // Banjo
    std::cout << head_video_game_node->name << std::endl;

    std::cout << "-----------------------------------------" << std::endl;

    std::vector<std::string> robo_vector = {
        "Hank-44",
        "Warren-21",
        "Mellon-Tech",
        "Eggplant-Head",
    };

    std::vector<std::string> robo_vector_clone = robo_vector;
    // Vector
    std::cout << robo_vector_clone[2] << std::endl;
    // 0x16f771e20
    std::cout << &robo_vector << std::endl;
    // 0x16f771df0
    std::cout << &robo_vector_clone << std::endl;

    robo_vector_clone.push_back("Bender");

   // Eggplant-Head
    std::cout << robo_vector[robo_vector.size() - 1] << std::endl;
    // Bender
    std::cout << robo_vector_clone[robo_vector_clone.size() - 1] << std::endl;

    std::cout << "-----------------------------------------------------" << std::endl;
    std::cout << "-----------------------------------------------------" << std::endl;

    std::vector<std::string> hammerhead_vector = {
        "Hammerhead",
        "Taylor",
        "Wibaux",
        "Harvey",
        "Geometry Man"
    };

    std::vector<std::string> *hammerhead_vector_clone = &hammerhead_vector;

    // Hammerhead
    std::cout << hammerhead_vector_clone->at(0) << std::endl;
    // Hammerhead
    std::cout << hammerhead_vector.at(0) << std::endl;

    hammerhead_vector_clone->push_back("Pickerel Cola CEO");

    // Pickerel Cola CEO
    std::cout << hammerhead_vector[hammerhead_vector.size() - 1] << std::endl;
    // Pickerel Cola CEO
    std::cout << hammerhead_vector_clone->at(hammerhead_vector_clone->size() - 1) << std::endl;
    // Geometry Man
    std::cout << hammerhead_vector_clone->at(4) << std::endl;
    // 0x16d429d48
    std::cout << &hammerhead_vector << std::endl;
    // 0x16aebdd48
    std::cout << hammerhead_vector_clone << std::endl;
    // 0x1029d78b0
    std::cout << &hammerhead_vector[0] << std::endl;

    std::string addison_rae = {'A', 'd', 'd', 'i', 's', 'o', 'n', ' ', 'R', 'a', 'e'};

    // Addison Rae
    std::cout << addison_rae << std::endl;
    // 0x16cf4dcf0
    std::cout << &addison_rae << std::endl;
    // A
    std::cout << addison_rae.at(0) << std::endl;
    // Addison Rae
    std::cout << &addison_rae.at(0) << std::endl;
    // d
    std::cout << addison_rae.at(1) << std::endl;
    // ddison Rae
    std::cout << &addison_rae.at(1) << std::endl;
    // 11
    std::cout << addison_rae.size() << std::endl;
    // R
    std::cout << addison_rae.at(8) << std::endl;
    // Rae
    std::cout << &addison_rae.at(8) << std::endl;

    char s_1 = 'S';
    char k_1 = 'k';
    char y_1 = 'y';
    char space_1 = ' ';
    char f_1 = 'F';
    char e_1 = 'e';
    char r_1 = 'r';
    char r_2 = 'r';
    char e_2 = 'e';
    char i_1 = 'i';
    char r_3 = 'r';
    char a_1 = 'a';

    std::string sky_ferreira_str = { s_1, k_1, y_1, space_1, f_1, e_1, r_1, r_2, e_2, i_1, r_3, a_1 };

    // Sky Ferreira 
    std::cout << sky_ferreira_str << std::endl;
    // 22
    std::cout << sky_ferreira_str.capacity() << std::endl;

    std::string *sky_ferreira_ptr = &sky_ferreira_str;

    *sky_ferreira_ptr = "Sky Ferreira. Night Time, My Time.";

    // Sky Ferreira. Night Time, My Time.
    std::cout << sky_ferreira_str << std::endl;

    std::string camila_mendes = "Camila Mendes";
    std::string lili_reinhart = "Lili Reinhart";
    std::string madelaine_petsch = "Madelaine Petsch";
    std::string lainey_wilson = "Lainey Wilson";
    std::string kiki_palmer = "Kiki Palmer";
    std::string alicia_vikander = "Alicia Vikander";
    
    TwoWayNode *camila_mendes_node = new TwoWayNode(camila_mendes);
    TwoWayNode *lili_reinhart_node = new TwoWayNode(lili_reinhart);
    TwoWayNode *madelaine_petsch_node = new TwoWayNode(madelaine_petsch);
    TwoWayNode *lainey_wilson_node = new TwoWayNode(lainey_wilson);
    TwoWayNode *kiki_palmer_node = new TwoWayNode(kiki_palmer);
    TwoWayNode *alicia_vikander_node = new TwoWayNode(alicia_vikander);
    TwoWayNode *addison_rae_node = new TwoWayNode(addison_rae);

    camila_mendes_node->next = lili_reinhart_node;

    lili_reinhart_node->prev = camila_mendes_node;
    lili_reinhart_node->next = madelaine_petsch_node;

    madelaine_petsch_node->prev = lili_reinhart_node;
    madelaine_petsch_node->next = lainey_wilson_node;

    lainey_wilson_node->prev = madelaine_petsch_node;
    lainey_wilson_node->next = kiki_palmer_node;

    kiki_palmer_node->prev = lainey_wilson_node;
    kiki_palmer_node->next = alicia_vikander_node;

    alicia_vikander_node->prev = kiki_palmer_node;
    alicia_vikander_node->next = addison_rae_node;

    addison_rae_node->prev = kiki_palmer_node;

    TwoWayNode *cool_girl_node_2 = camila_mendes_node;

    // Camila Mendes
    std::cout << cool_girl_node_2->name << std::endl;
    // 14
    std::cout << cool_girl_node_2->next->id << std::endl;

    std::cout << "-----------------------------------------" << std::endl;

    while (cool_girl_node_2->next != nullptr) {
        // Camila Mendes
        // Lili Reinhart
        // Madelaine Petsch
        // Lainey Wilson
        // Kiki Palmer
        // Alicia Vikander
        std::cout << cool_girl_node_2->name << std::endl;
        cool_girl_node_2 = cool_girl_node_2->next;
        if (cool_girl_node_2->next == nullptr) {
            // Addison Rae
            std::cout << cool_girl_node_2->name << std::endl;
        }
    }

    std::cout << "-----------------------------------------------------" << std::endl;

    std::string milly_alcock = { 'M', 'i', 'l', 'l', 'y', ' ', 'A', 'l', 'c', 'o', 'c', 'k' };

   // Milly Alcock 
    std::cout << milly_alcock << std::endl;

    std::string madison_beer = "Madison Beer";

    // Madison Beer
    std::cout << madison_beer << std::endl;

    std::string *madison_beer_ptr = &madison_beer;

    // 0x16fa8da28
    std::cout << madison_beer_ptr << std::endl;

    *madison_beer_ptr = "Madison Beer's best song is Fools";

    // Madison Beer's best song is Fools
    std::cout << madison_beer << std::endl;

    *madison_beer_ptr = "Madison Beer";

    // Madison Beer
    std::cout << madison_beer << std::endl;

    std::cout << "----------------------------------------------------------------" << std::endl;
    std::cout << "----------------------------------------------------------------" << std::endl;

    std::unordered_map<std::string, TwoWayNode> cool_girl_map;

    cool_girl_map["Sasha Calle"] = *sasha_calle_node;
    cool_girl_map["Sky Ferreira"] = *sky_ferreira_node;
    cool_girl_map["Addie Flynn"] = *addie_flynn_node;
    cool_girl_map["Noomie Rapace"] = *noomie_rapace_node;
    cool_girl_map["Jessica Henwick"] = *jessica_henwick_node;
    cool_girl_map["Maika Monroe"] = *maika_monroe_node;
    cool_girl_map["Anna Sawai"] = *anna_sawai_node;
    cool_girl_map["Victoria Justice"] = *victoria_justice_node;

    // Sasha Calle
    std::cout << cool_girl_map["Sasha Calle"].name << std::endl;
    // Sky Ferreira
    std::cout << cool_girl_map["Sky Ferreira"].name << std::endl;

    std::unordered_map<std::string, TwoWayNode*> cool_girl_map_2;

    cool_girl_map_2["Alicia Vikander"] = alicia_vikander_node;
    cool_girl_map_2["Camila Mendes"] = camila_mendes_node;
    cool_girl_map_2["Addison Rae"] = addison_rae_node;

    // Alicia Vikander
    std::cout << cool_girl_map_2["Alicia Vikander"]->name << std::endl;
    // Camila Mendes
    std::cout << cool_girl_map_2["Camila Mendes"]->name << std::endl;
    // Addison Rae
    std::cout << cool_girl_map_2["Addison Rae"]->name << std::endl;

    std::cout << "-----------------------------------------------" << std::endl;

    std::set<int> nums_set = { 1, 2, 3, 4, 5 };

    // 1 (true)
    std::cout << nums_set.contains(1) << std::endl;
    // 0 (false)
    std::cout << nums_set.contains(10) << std::endl;

    std::cout << "---------------------------------------------" << std::endl;

    // 0x105375b20
    std::cout << sky_ferreira_node << std::endl;
    // Sky Ferreira
    std::cout << sky_ferreira_node->name << std::endl;
    // 0x105375b20
    std::cout << &sky_ferreira_node->name << std::endl;

    std::vector<TwoWayNode*> cool_girl_node_vector = {
        sasha_calle_node,
        sky_ferreira_node,
        addie_flynn_node,
        noomie_rapace_node,
        jessica_henwick_node,
        maika_monroe_node,
        anna_sawai_node,
        victoria_justice_node,
    };

    // Sasha Calle
    std::cout << cool_girl_node_vector[0]->name << std::endl;
    // Sky Ferreira
    std::cout << cool_girl_node_vector[1]->name << std::endl;
    // Sky Ferreira
    std::cout << cool_girl_node_vector[0]->next->name << std::endl;
    // 0x10569dc20
    std::cout << cool_girl_node_vector[cool_girl_node_vector.size() - 1] << std::endl;

    std::string madelyn_cline = "Madelyn Cline";

    // Madelyn Cline
    std::cout << madelyn_cline << std::endl;

    std::cout << "-----------------------------------------" << std::endl;

    std::string taylor_anderson_heide = "Taylor Anderson-Heide";
    std::string cory_thiesse = "Cory Thiesse";
    std::string tara_peterson = "Tara Peterson";
    std::string tabitha_peterson = "Tabitha Peterson";
    
    TwoWayNode *taylor_anderson_heide_node = new TwoWayNode(taylor_anderson_heide);
    TwoWayNode *cory_thiesse_node = new TwoWayNode(cory_thiesse);
    TwoWayNode *tara_peterson_node = new TwoWayNode(tara_peterson);
    TwoWayNode *tabitha_peterson_node = new TwoWayNode(tabitha_peterson);

    taylor_anderson_heide_node->next = cory_thiesse_node;

    cory_thiesse_node->prev = taylor_anderson_heide_node;
    cory_thiesse_node->next = tara_peterson_node;

    tara_peterson_node->prev = cory_thiesse_node;
    tara_peterson_node->next = tabitha_peterson_node;

    tabitha_peterson_node->prev = tara_peterson_node;
    
    TwoWayNode *usa_womens_curling_team = taylor_anderson_heide_node;
    
    // 28
    std::cout << usa_womens_curling_team->id << std::endl;

    // Taylor Anderson-Heide
    std::cout << usa_womens_curling_team->name << std::endl;

    // 29
    std::cout << usa_womens_curling_team->next->id << std::endl;

    // Cory Thiesse
    std::cout << usa_womens_curling_team->next->name << std::endl;

    // 30
    std::cout << usa_womens_curling_team->next->next->id << std::endl;

    // Tara Peterson
    std::cout << usa_womens_curling_team->next->next->name << std::endl;

    // 31
    std::cout << usa_womens_curling_team->next->next->next->id << std::endl;

    // Tabitha Peterson
    std::cout << usa_womens_curling_team->next->next->next->name << std::endl;

    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    while (usa_womens_curling_team->next != nullptr) {
        // Taylor Anderson-Heide
        // Cory Thiesse
        // Tara Peterson
        std::cout << usa_womens_curling_team->name << std::endl;
        usa_womens_curling_team = usa_womens_curling_team->next;

        if (usa_womens_curling_team->next == nullptr) {
            // Tabitha Peterson
            std::cout << usa_womens_curling_team->name << std::endl;
        }
    }

    std::cout << "------------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------------" << std::endl;

    // 31
    std::cout << usa_womens_curling_team->id << std::endl;

    // Tabitha Peterson
    std::cout << usa_womens_curling_team->name << std::endl;

    std::cout << "------------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------------" << std::endl;

    while (usa_womens_curling_team->prev != nullptr) {
        // Tabitha Peterson
        // Tara Peterson
        // Cory Thiesse
        std::cout << usa_womens_curling_team->name << std::endl;
        usa_womens_curling_team = usa_womens_curling_team->prev;
        if (usa_womens_curling_team->prev == nullptr) {
            // Taylor Anderson-Heide
            std::cout << usa_womens_curling_team->name << std::endl;
        }
    }

    std::cout << "--------------------------------------------------------" << std::endl;

    // 28
    std::cout << usa_womens_curling_team->id << std::endl;

    // Taylor Anderson-Heide
    std::cout << usa_womens_curling_team->name << std::endl;

    std::cout << "--------------------------------------------------------" << std::endl;

    // 5
    // 4
    // 3
    // 2
    // 1
    printNumRecursion(5);

    std::cout << "---------------------------------------------------------" << std::endl;

    int num_1 = 18 % 10;

    // 8
    std::cout << num_1 << std::endl;

    int num_2 = 18 / 10;

    // 1
    std::cout << num_2 << std::endl;

    int num_3 = 798;

    int num_4 = 654;

    // 1452
    std::cout << num_3 + num_4 << std::endl;

    // 1353
    std::cout << 798 + 654 << std::endl;

    OneWayNode *c_1 = new OneWayNode(8);
    OneWayNode *c_2 = new OneWayNode(9);
    OneWayNode *c_3 = new OneWayNode(7);

    OneWayNode *d_1 = new OneWayNode(4);
    OneWayNode *d_2 = new OneWayNode(5);
    OneWayNode *d_3 = new OneWayNode(6);

    
    c_1->next = c_2;
    c_2->next = c_3;

    d_1->next = d_2;
    d_2->next = d_3;

    // 5
    std::cout << 5 % 10 << std::endl;
    // 975
    std::cout << 543 + 432 << std::endl;
    // 0
    std::cout << 5 / 10 << std::endl;

    OneWayNode *sum_node_1 = reverseSum(c_1, d_1);

    std::cout << sum_node_1->val << std::endl;

    OneWayNode *g_1 = new OneWayNode(2);
    OneWayNode *g_2 = new OneWayNode(3);

    g_1->next = g_2;


    OneWayNode *h_1 = new OneWayNode(4);
    OneWayNode *h_2 = new OneWayNode(5);

    h_1->next = h_2;

    // 86
    std::cout << 54 + 32 << std::endl;

    OneWayNode *sum_node_2 = reverseSum(g_1, h_1);

    std::cout << sum_node_2->next->val << std::endl;

    std::cout << __cplusplus << std::endl;

    TwoWayNode *crash_bandicoot_node = new TwoWayNode("Crash Bandicoot");
    TwoWayNode *neo_cortex_node = new TwoWayNode("Neo Cortex");
    TwoWayNode *coco_bandicoot_node = new TwoWayNode("Coco Bandicoot");
    TwoWayNode *tiny_tiger_node = new TwoWayNode("Tiny Tiger");
    TwoWayNode *dingodile_node = new TwoWayNode("Dingodile");
    TwoWayNode *n_ginn_node = new TwoWayNode("N. Ginn");
    TwoWayNode *ripper_roo_node = new TwoWayNode("Ripper Roo");
    TwoWayNode *crunch_bandicoot_node = new TwoWayNode("Crunch Bandicoot");
    TwoWayNode *n_trance_node = new TwoWayNode("N. Trance");
    TwoWayNode *spyro_node = new TwoWayNode("Spyro");

    crash_bandicoot_node->next = neo_cortex_node;

    neo_cortex_node->prev = crash_bandicoot_node;
    neo_cortex_node->next = coco_bandicoot_node;

    coco_bandicoot_node->prev = neo_cortex_node;
    coco_bandicoot_node->next = tiny_tiger_node;

    tiny_tiger_node->prev = coco_bandicoot_node;
    tiny_tiger_node->next = dingodile_node;

    dingodile_node->prev = tiny_tiger_node;
    dingodile_node->next = n_ginn_node;

    n_ginn_node->prev = dingodile_node;
    n_ginn_node->next = ripper_roo_node;

    ripper_roo_node->prev = n_ginn_node;
    ripper_roo_node->next = crunch_bandicoot_node;

    crunch_bandicoot_node->prev = ripper_roo_node;
    crunch_bandicoot_node->next = n_trance_node;

    n_trance_node->prev = crunch_bandicoot_node;
    n_trance_node->next = spyro_node;

    spyro_node->prev = n_trance_node;

    TwoWayNode *crash_nitro_cart_linked_list = crash_bandicoot_node;

    std::cout << "------------------------------------------------------" << std::endl;

    while (crash_nitro_cart_linked_list != nullptr) {
        // Crash Bandicoot
        // Neo Cortex
        // Coco Bandicoot
        // Tiny Tiger
        // Dingodile
        // N. Ginn
        // Ripper Roo
        // Crunch Bandicoot
        // N. Trance
        // Spyro
        std::cout << crash_nitro_cart_linked_list->name << std::endl;
        crash_nitro_cart_linked_list = crash_nitro_cart_linked_list->next;
    }

    std::cout << "------------------------------------------------------" << std::endl;

    // 32
    std::cout << crash_bandicoot_node->id << std::endl;
    // 33
    std::cout << neo_cortex_node->id << std::endl;
    // 34
    std::cout << coco_bandicoot_node->id << std::endl;
    // 35
    std::cout << tiny_tiger_node->id << std::endl;
    // 36
    std::cout << dingodile_node->id << std::endl;
    // 37
    std::cout << n_ginn_node->id << std::endl;

    std::cout << "---------------------------------------------------------" << std::endl;

    std::vector<std::string> cool_girl_str_vector = {
        sasha_calle_node->name,
        sky_ferreira_node->name,
        addie_flynn_node->name,
        addison_rae_node->name,
        victoria_justice_node->name,
        jessica_henwick_node->name,
    };

    for (int i_9 = 0; i_9 < cool_girl_str_vector.size(); i_9++) {
        // Sasha Calle
        // Sky Ferreira
        // Addie Flynn
        // Addison Rae
        // Victoria Justice
        // Jessica Henwick
        std::cout << cool_girl_str_vector[i_9] << std::endl;
    }

    // 6
    std::cout << cool_girl_str_vector.size() << std::endl;
    // 6
    std::cout << cool_girl_str_vector.capacity() << std::endl;
    // 7
    std::cout << 7 << std::endl;

    std::unordered_map<int, std::string> cool_girl_map_3;
    cool_girl_map_3[sasha_calle_node->id] = sasha_calle_node->name;
    cool_girl_map_3[sky_ferreira_node->id] = sky_ferreira_node->name;
    cool_girl_map_3[addie_flynn_node->id] = addie_flynn_node->name;
    cool_girl_map_3[maika_monroe_node->id] = maika_monroe_node->name;
    cool_girl_map_3[anna_sawai_node->id] = anna_sawai_node->name;

    // Sasha Calle
    std::cout << cool_girl_map_3.at(sasha_calle_node->id) << std::endl;
    // Maika Monroe
    std::cout << cool_girl_map_3.at(maika_monroe_node->id) << std::endl;
    // 5
    std::cout << cool_girl_map_3.size() << std::endl;
    // 1 (true)
    std::cout << cool_girl_map_3.contains(anna_sawai_node->id) << std::endl;

    std::cout << "-----------------------------------------------------------------" << std::endl;

    // Taylor Anderson-Heide
    std::cout << usa_womens_curling_team->name << std::endl;

    std::cout << "-----------------------------------------------------------------" << std::endl;

    // nullptr
    std::cout << nullptr << std::endl;

    std::cout << "--------------------------------------------------" << std::endl;

    OneWayNode *j_1 = new OneWayNode(4);
    OneWayNode *j_2 = new OneWayNode(7);
    OneWayNode *j_3 = new OneWayNode(9);
    OneWayNode *j_4 = new OneWayNode(2);

    j_1->next = j_2;
    j_2->next = j_3;
    j_3->next = j_4;

    OneWayNode *reverse_list_1 = reverseLinkedList(j_1);

    // 2
    std::cout << reverse_list_1->val << std::endl;
    // 9
    std::cout << reverse_list_1->next->val << std::endl;
    // 7
    std::cout << reverse_list_1->next->next->val << std::endl;
    // 4
    std::cout << reverse_list_1->next->next->next->val << std::endl;

    std::string meghann_fahy = "Meghann Fahy";

    std::string *meghann_fahy_ptr = &meghann_fahy;

    // Meghann Fahy
    std::cout << meghann_fahy << std::endl;
    // 0x16d27d338
    std::cout << meghann_fahy_ptr << std::endl;
    // 0x16f3f9338
    std::cout << &meghann_fahy << std::endl;
    // Meghann Fahy
    std::cout << *meghann_fahy_ptr << std::endl;

    std::vector<std::string> robo_vector_3 = {
        "Hank-44",
        "Warren-21",
        "Mellon-Tech",
        "Eggplant-Head",
    };

    // 0x16fc412b8
    std::cout << &robo_vector_3 << std::endl;

    std::vector<std::string> *robo_vector_4 = &robo_vector_3;

    // Mellon-Tech
    std::cout << robo_vector_4->at(2) << std::endl;
    // 4
    std::cout << robo_vector_4->size() << std::endl;

    int num_101 = 101;
    int num_102 = 102;
    int num_103 = 103;
    int num_104 = 104;
    int num_105 = 105;

    std::vector<int> nums_vector = {
        num_101,
        num_102,
        num_103,
        num_104,
        num_105,
    };

    int char_to_int_1 = '4' - 0;
    int char_to_int_2 = '7' - 0;

    // 13111 (look into why this is)
    std::cout << char_to_int_2 << std::endl;
    // 52 (look into why this is)
    std::cout << char_to_int_1 << std::endl;

    int char_to_int_3 = '9' - '0';
    int char_to_int_4 = '5' - '0';
    int char_to_int_5 = 'w' - '0';
    int char_to_int_6 = '0' - '0';

    // 9
    std::cout << char_to_int_3 << std::endl;
    // 5
    std::cout << char_to_int_4 << std::endl;
    // 71
    std::cout << char_to_int_5 << std::endl;
    // 0
    std::cout << char_to_int_6 << std::endl;

    int min_32 = -2147483648;
    int max_32 = 2147483647;

    // -2147483648
    std::cout << min_32 << std::endl;
    // 2147483647
    std::cout << max_32 << std::endl;

    int char_to_int_7 = '2' - '0';
    int char_to_int_8 = '5' - '0';
    int char_to_int_9 = '9' - '0';
    
    // 2
    std::cout << char_to_int_7 << std::endl;
    // 5
    std::cout << char_to_int_8 << std::endl;
    // 9
    std::cout << char_to_int_9 << std::endl;

    int char_to_int_10 = 'a' - '0';
    int char_to_int_11 = 'b' - '0';
    int char_to_int_12 = 'c' - '0';

    // 49
    std::cout << char_to_int_10 << std::endl;
    // 50
    std::cout << char_to_int_11 << std::endl;
    // 51
    std::cout << char_to_int_12 << std::endl;

    int char_to_int_13 = '!' - '0';
    int char_to_int_14 = '0' - '0';
    int char_to_int_15 = '-' - '0';

    // -15
    std::cout << char_to_int_13 << std::endl;
    // 0
    std::cout << char_to_int_14 << std::endl;
    // -3
    std::cout << char_to_int_15 << std::endl;

    int num_41 = 031;

    // 25 (base 8)
    std::cout << num_41 << std::endl;

    std::cout << "-------------------------------------------------------" << std::endl;

    std::string str_num_1 = "456";
    int test_num_1 = 1;

    for (int i_2 = 0; i_2 < str_num_1.size(); i_2++) {
        if (i_2 == 0) {
            test_num_1 = str_num_1.at(i_2) - '0';
        }
        else {
            test_num_1 = (test_num_1 * 10) + (str_num_1.at(i_2) - '0');
        }
    }

    // 456
    std::cout << test_num_1 << std::endl;

    std::cout << "----------------------------------------------------------" << std::endl;

    std::string str_num_2 = "0345";
    std::string str_num_3 = "234";
    std::string str_num_4 = "78";
    std::string str_num_5 = "-0567";
    std::string str_num_6 = "-0045";
    std::string str_num_7 = "00037fforo0xc";
    std::string str_num_8 = "0-1";
    std::string str_num_9 = "-005609";
    std::string str_num_10 = "words and 987";
    std::string str_num_11 = "  -042";
    std::string str_num_12 = "-91283472332";
    std::string str_num_13 = ".1";
    std::string str_num_14 = "+-12";

    int reNum1 = stringToInteger(str_num_2);
    int reNum2 = stringToInteger(str_num_3);
    int reNum3 = stringToInteger(str_num_4);
    int reNum4 = stringToInteger(str_num_5);
    int reNum5 = stringToInteger(str_num_6);
    int reNum6 = stringToInteger(str_num_7);
    int reNum7 = stringToInteger(str_num_8);
    int reNum8 = stringToInteger(str_num_9);
    int reNum9 = stringToInteger(str_num_10);
    int reNum10 = stringToInteger(str_num_11);
    int reNum11 = stringToInteger(str_num_12);
    int reNum12 = stringToInteger(str_num_13);

    // 345
    std::cout << reNum1 << std::endl;
    // 234
    std::cout << reNum2 << std::endl;
    // 78
    std::cout << reNum3 << std::endl;
    // -567
    std::cout << reNum4 << std::endl;
    // -45
    std::cout << reNum5 << std::endl;
    // 37
    std::cout << reNum6 << std::endl;
    // 0
    std::cout << reNum7 << std::endl;
    // -5609
    std::cout << reNum8 << std::endl;
    // 0
    std::cout << reNum9 << std::endl;
    // -42
    std::cout << reNum10 << std::endl;
    // -2147483648
    std::cout << reNum11 << std::endl;

    std::cout << reNum12 << std::endl;

    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    int reNum13 = stringToIntegerClone(str_num_2);
    int reNum14 = stringToIntegerClone(str_num_3);
    int reNum15 = stringToIntegerClone(str_num_4);
    int reNum16 = stringToIntegerClone(str_num_5);
    int reNum17 = stringToIntegerClone(str_num_6);
    int reNum18 = stringToIntegerClone(str_num_7);
    int reNum19 = stringToIntegerClone(str_num_8);
    int reNum20 = stringToIntegerClone(str_num_9);
    int reNum21 = stringToIntegerClone(str_num_10);
    int reNum22 = stringToIntegerClone(str_num_11);
    int reNum23 = stringToIntegerClone(str_num_12);
    int reNum24 = stringToIntegerClone(str_num_13);
    int reNum25 = stringToIntegerClone(str_num_14);

    
    std::cout << reNum13 << std::endl;

    std::cout << reNum14 << std::endl;

    std::cout << reNum15 << std::endl;

    std::cout << reNum16 << std::endl;

    std::cout << reNum17 << std::endl;

    std::cout << reNum18 << std::endl;

    std::cout << reNum19 << std::endl;

    std::cout << reNum20 << std::endl;

    std::cout << reNum21 << std::endl;

    std::cout << reNum22 << std::endl;

    std::cout << reNum23 << std::endl;

    std::cout << reNum24 << std::endl;

    std::cout << reNum25 << std::endl;


    std::cout << "--------------------------------------------------------------" << std::endl;
    std::cout << "--------------------------------------------------------------" << std::endl;

    std::string tristin_mays = "  Tristin Mays";

    int tristin_index = 0;

    while (tristin_mays.at(tristin_index) == ' ') {
        tristin_index++;
        if (tristin_index == tristin_mays.size() - 1) {
            break;
        }
    }

    // tristen_index: 2
    std::cout << "tristin_index: " << tristin_index << std::endl;

    std::cout << "-------------------------------------------------------------" << std::endl;
    std::cout << "-------------------------------------------------------------" << std::endl;

    std::string paul_robinette = "Paul Robinette";
    std::string claire_kincaid = "Claire Kincaid";
    std::string connie_rubirosa = "Connie Rubirosa";
    std::string abbie_carmichael = "Abbie Carmichael";
    std::string alexandra_borgia = "Alexandra Borgia";
    std::string serena_southerlyn = "Serena Southerlyn";
    std::string carey_lowell = "Carey Lowell";
    std::string samantha_maroun = "Samantha Maroun";

    TwoWayNode *paul_robinette_node = new TwoWayNode(paul_robinette);
    TwoWayNode *claire_kincaid_node = new TwoWayNode(claire_kincaid);
    TwoWayNode *connie_rubirosa_node = new TwoWayNode(connie_rubirosa);
    TwoWayNode *abbie_carmichael_node = new TwoWayNode(abbie_carmichael);
    TwoWayNode *alexandra_borgia_node = new TwoWayNode(alexandra_borgia);
    TwoWayNode *serena_southerlyn_node = new TwoWayNode(serena_southerlyn);
    TwoWayNode *carey_lowell_node = new TwoWayNode(carey_lowell);
    TwoWayNode *samantha_maroun_node = new TwoWayNode(samantha_maroun);

    paul_robinette_node->next = claire_kincaid_node;
    
    claire_kincaid_node->prev = paul_robinette_node;
    claire_kincaid_node->next = carey_lowell_node;
    
    carey_lowell_node->prev = claire_kincaid_node;
    carey_lowell_node->next = abbie_carmichael_node;
    
    abbie_carmichael_node->prev = carey_lowell_node;
    abbie_carmichael_node->next = serena_southerlyn_node;

    serena_southerlyn_node->prev = abbie_carmichael_node;
    serena_southerlyn_node->next = alexandra_borgia_node;

    alexandra_borgia_node->prev = serena_southerlyn_node;
    alexandra_borgia_node->next = connie_rubirosa_node;

    connie_rubirosa_node->prev = alexandra_borgia_node;
    connie_rubirosa_node->next = samantha_maroun_node;

    samantha_maroun_node->prev = connie_rubirosa_node;

    TwoWayNode *law_and_order_adas = paul_robinette_node;

    while (law_and_order_adas->next != nullptr) {
        // Paul Robinette
        // Claire Kincaid
        // Carey Lowell
        // Abbie Carmichael
        // Serena Sotherlyn
        // Alexandra Borgia
        // Connie Rubirosa
        std::cout << law_and_order_adas->name << std::endl;
        law_and_order_adas = law_and_order_adas->next;
        if (law_and_order_adas->next == nullptr) {
            // Samantha Maroun
            std::cout << law_and_order_adas->name << std::endl;
        }
    }

    std::cout << "---------------------------------------------" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    // Samantha Maroun
    std::cout << law_and_order_adas->name << std::endl;

    std::cout << "---------------------------------------------" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    while (law_and_order_adas->prev != nullptr) {
        // Samantha Maroun
        // Connie Rubirosa
        // Alexandra Borgia
        // Serena Southerlyn
        // Abbie Carmichael
        // Carey Lowell
        // Claire Kincaid
        std::cout << law_and_order_adas->name << std::endl;
        law_and_order_adas = law_and_order_adas->prev;
        if (law_and_order_adas->prev == nullptr) {
            // Paul Robinette
            std::cout << law_and_order_adas->name << std::endl;
        }
    }

    std::cout << "----------------------------------------------" << std::endl;
    std::cout << "----------------------------------------------" << std::endl;

    // Paul Robinette
    std::cout << law_and_order_adas->name << std::endl;

    std::string rachel_leigh_cook = {
        'R', 'a', 'c', 'h', 'e', 'l', ' ',
        'L', 'e', 'i', 'g', 'h', ' ',
        'C', 'o', 'o', 'k'
    };

    // Rachel Leigh Cook
    std::cout << rachel_leigh_cook << std::endl;
    // R
    std::cout << rachel_leigh_cook[0] << std::endl;
    // 34 (ascii number)
    std::cout << rachel_leigh_cook[0] - '0' << std::endl;
    // R
    std::cout << rachel_leigh_cook.at(0) << std::endl;

    std::cout << "--------------------------------------------------" << std::endl;

    std::string rachel_leigh_cook_clone = "rachel leigh cook";

    // rachel leigh cook
    std::cout << rachel_leigh_cook_clone << std::endl;
    // r
    std::cout << rachel_leigh_cook_clone[0] << std::endl;
    // 66 (ascii number)
    std::cout << rachel_leigh_cook_clone[0] - '0' << std::endl;

    int rachel_leigh_cook_int_1 = (rachel_leigh_cook[0] - '0') + (rachel_leigh_cook_clone[0] - '0');

    // 100
    std::cout << rachel_leigh_cook_int_1 << std::endl;

    int t_ascii_case_sum = ('t' - '0') + ('T' - '0');

    int u_char_int_ascii = ('u' - '0') + ('U' - '0');

    int y_ascii_case_sum = ('y' - '0') + ('Y' - '0');

    // 104
    std::cout << t_ascii_case_sum << std::endl;
    // 114
    std::cout << y_ascii_case_sum << std::endl;
    // 106
    std::cout << u_char_int_ascii << std::endl;

    std::string blank_space_1 = " ";
    char blank_space_2 = ' ';

    // -16
    std::cout << blank_space_1[0] - '0' << std::endl;
    // -16
    std::cout << blank_space_2 - '0' << std::endl;

    std::cout << "------------------------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------------------------" << std::endl;

    std::vector<std::string> anagrams_1 = { "eat", "tea", "tan", "ate", "nat", "bat" };

    std::vector<std::string> anagrams_2 = { "red", "der" };

    std::vector<std::string> anagrams_3 = { "a" };

    std::string inde_navarrette = "Inde Navarrette";

    std::unordered_map<int, std::vector<std::string>> test_map;
    
    test_map[1] = {};

    test_map[1].push_back(crash_bandicoot);
    test_map[1].push_back(neo_cortex);

    // Crash Bandicoot
    std::cout << test_map.at(1).at(0) << std::endl;
    // Neo Cortex
    std::cout << test_map.at(1).at(1) << std::endl;
    // 2
    std::cout << test_map.at(1).size() << std::endl;
    // Crash Bandicoot
    std::cout << crash_bandicoot << std::endl;

    
    std::string test_string_1 = "dcba";

    std::string test_string_2 = "hgfe";

    std::string test_string_3 = "zyxw";

    std::sort(test_string_1.begin(), test_string_1.end());

    std::sort(test_string_2.begin(), test_string_2.end());

    std::sort(test_string_3.begin(), test_string_3.end());

    // abcd
    std::cout << test_string_1 << std::endl;
    // efgh
    std::cout << test_string_2 << std::endl;
    // wxyz
    std::cout << test_string_3 << std::endl;

    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    std::unordered_map<int, std::string> sorted_strings;

    sorted_strings[0] = test_string_1;
    sorted_strings[1] = test_string_2;
    sorted_strings[2] = test_string_3;

    for (const auto &[key, val] : sorted_strings) {
        // wxyz
        // efgh
        // abcd
        std::cout << key << ": " << val << std::endl;
    }

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    std::vector<std::vector<std::string>> group_anagrams_1 = groupAnagrams(anagrams_1);
    std::vector<std::vector<std::string>> group_anagrams_2 = groupAnagrams(anagrams_2);
    std::vector<std::vector<std::string>> group_anagrams_3 = groupAnagrams(anagrams_3);

    
    std::cout << group_anagrams_1.size() << std::endl;

    std::cout << group_anagrams_2.size() << std::endl;

    std::cout << group_anagrams_3.size() << std::endl;

    std::cout << "---------------------------------------------" << std::endl;

    int i_2 = 0;
    for (; i_2 < group_anagrams_1[0].size(); i_2++) {
        std::cout << group_anagrams_1[0][i_2] << std::endl;
    }

    std::cout << "---------------------------------------------" << std::endl;

    int i_3 = 0;
    for (; i_3 < group_anagrams_1[1].size(); i_3++) {
        std::cout << group_anagrams_1[1][i_3] << std::endl;
    }

    std::cout << "--------------------------------------------" << std::endl;

    int i_4 = 0;
    for (; i_4 < group_anagrams_1[2].size(); i_4++) {
        std::cout << group_anagrams_1[2][i_4] << std::endl;
    }

    std::cout << "--------------------------------------------" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;

    std::vector<int> top_k_freq_1 = { 1, 1, 1, 2, 2, 3 };

    std::vector<int> top_k_freq_2 = { 1 };

    std::vector<int> top_k_freq_3 = { 1, 2, 1, 2, 1, 2, 3, 1, 3, 2 };

    std::vector<int> frequency_1 = topKElements(top_k_freq_1, 2);

    std::vector<int> frequency_2 = topKElements(top_k_freq_2, 1);

    std::vector<int> frequency_3 = topKElements(top_k_freq_3, 2);

    // 2
    std::cout << frequency_1.size() << std::endl;

    int i_5 = 0;
    for (; i_5 < frequency_1.size(); i_5++) {
        std::cout << frequency_1[i_5] << std::endl;
    }

    std::cout << "-------------------------------------------------" << std::endl;

    std::cout << frequency_2.size() << std::endl;

    int i_6 = 0;
    for (; i_6 < frequency_2.size(); i_6++) {
        std::cout << frequency_2[i_6] << std::endl;
    }

    std::cout << "-------------------------------------------------" << std::endl;

    std::cout << frequency_3.size() << std::endl;

    int i_7 = 0;
    for (; i_7 < frequency_3.size(); i_7++) {
        std::cout << frequency_3[i_7] << std::endl;
    }



    // deleted off of the heap to prevent a memory leak
    delete sasha_calle_node;
    delete sky_ferreira_node;
    delete addie_flynn_node;
    delete noomie_rapace_node;
    delete jessica_henwick_node;
    delete maika_monroe_node;
    delete anna_sawai_node;
    delete victoria_justice_node;

    // deleted off of the heap to prevent a memory leak
    delete banjo_node;
    delete kazooie_node;
    delete ratchet_node;
    delete clank_node;

    // deleted off of the heap to prevent a memory leak
    delete camila_mendes_node;
    delete lili_reinhart_node;
    delete madelaine_petsch_node;
    delete lainey_wilson_node;
    delete kiki_palmer_node;
    delete alicia_vikander_node;
    delete addison_rae_node;

    // deleted off of the heap to prevent a memory leak
    delete taylor_anderson_heide_node;
    delete cory_thiesse_node;
    delete tara_peterson_node;
    delete tabitha_peterson_node;

    // deleted off of the heap to prevent a memory leak
    delete c_1;
    delete c_2;
    delete c_3;
    delete d_1;
    delete d_2;
    delete d_3;
    delete g_1;
    delete g_2;
    delete h_1;
    delete h_2;

    // deleted off of the heap to prevent a memory leak
    while (sum_node_1 != nullptr) {
        OneWayNode *current = sum_node_1;
        sum_node_1 = sum_node_1->next;
        delete current;
    }

    // deleted off of the heap to prevent a memory leak
    while (sum_node_2 != nullptr) {
        OneWayNode *current = sum_node_2;
        sum_node_2 = sum_node_2->next;
        delete current;
    }

    // deleted off of the heap to prevent a memory leak
    while (reverse_list_1 != nullptr) {
        OneWayNode *current = reverse_list_1;
        reverse_list_1 = reverse_list_1->next;
        delete current;
    }

    // deleted off of the heap to prevent a memory leak
    delete crash_bandicoot_node;
    delete neo_cortex_node;
    delete coco_bandicoot_node;
    delete dingodile_node;
    delete tiny_tiger_node;
    delete n_ginn_node;
    delete ripper_roo_node;
    delete crunch_bandicoot_node;
    delete n_trance_node;
    delete spyro_node;

    // deleted off of the heap to prevent a memory leak
    delete j_1;
    delete j_2;
    delete j_3;
    delete j_4;

    // deleted off of the heap to prevent a memory leak
    delete carey_lowell_node;
    delete abbie_carmichael_node;
    delete serena_southerlyn_node;
    delete alexandra_borgia_node;
    delete connie_rubirosa_node;
    delete samantha_maroun_node;
    delete claire_kincaid_node;
    delete paul_robinette_node;

    return 37;
}