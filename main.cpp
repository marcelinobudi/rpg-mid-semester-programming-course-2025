#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>
#include <array>
#include <cassert>
using namespace std;

enum ItemType {
    SWORD,
    ARMOR,
    POTION,
    ACCESSORIES
};
struct ItemDamageAttribute{
    unsigned int damage = 0;
    float criticalDamage = 0;
    float criticalChance = 0;
};
struct ItemDefenseAttribute{
    unsigned int damageReduction = 0;
    unsigned int defModeDamageReductionAddition = 0;
};
struct ItemEffectAttribute {
    unsigned int hpAddition = 0;
    unsigned int hpRegeneration = 0;
    bool isEffectRemovedAfterFight = false;
    bool isRecoverAllHP = false;
    unsigned int damageAddition = 0; // hanya berlangsung dalam perang. Selama damage addition > 0, efek regenrasi HP tak berlaku
    unsigned int hpReductionWhenDamageAdded = 0;
    unsigned int energyAddition = 0; // berlangsung untuk seterusnya
    unsigned int energyRegeneration = 0;
};
struct Item {
    string name;
    ItemType type;
    float chanceToBeFound = 0;
    unsigned int energyUsage = 0;
    unsigned int energyAddition = 0;
    // damage atribute
    ItemDamageAttribute damage;
    // defense
    ItemDefenseAttribute defense;
    // efek
    ItemEffectAttribute effect;
};

struct Equipment{
    Item sword;
    Item armor;
    vector<Item> accessories;
};

enum EntityType {
    PLAYER,
    GOBLIN,
    MINION
};

struct Entity {
    string name;
    EntityType type;
    int HP;
    int energy;
    int energyUsage;
    int damage;
    int HPRegeneration;
    int energiRegeneration;
    float criticalChance;
    float criticalDamage;
    int damageReduction;
    Equipment equipment; //UNTUK SEMENTARA, equipment hanya fitur untuk player.
    vector<Item> inventory;
};

Entity player = {
    "player",
    PLAYER,
    100,
    20,
    0,
    5,
    5,
    5,
    0.10,
    0,
    0
};

Entity goblin1 = {
    "goblin 1",
    GOBLIN,
    30,
    20,
    5,
    15,
    3,
    8,
    0.05,
    0.05,
    0
};

Entity goblin2 = {
    "goblin 2",
    GOBLIN,
    40,
    24,
    4,
    20,
    2,
    6,
    0.10,
    0.10,
    0
};

Entity goblin3 = {
    "goblin 3",
    GOBLIN,
    30,
    20,
    7,
    40,
    2,
    6,
    0,
    0,
    0
};

Entity goblin4 = {
    "goblin 4",
    GOBLIN, 
    60,
    30,
    5,
    35,
    5,
    8,
    0.10,
    0.10,
    0
};

Entity finalBoss = {
    "boss",
    GOBLIN,
    120,
    30,
    5,
    40,
    10,
    5,
    0.05,
    0.10
};



Item sword1 = {
    "Pedang Level 1",
    SWORD,
    1, // sudah langsung diperoleh pemain
    3,
    0,
    {7, 0.20, 0.20}
};

Item sword2 = {
    "Pedang Level 2",
    SWORD,
    1, // langsung diperoleh pemain setelah melawan goblin 2
    4,
    0,
    {12, 0.40, 0.40}
};

Item sword3 = {
    "Pedang Level 3",
    SWORD,
    1, // langsung diperoleh pemain setelah melawan goblin 3
    5,
    0,
    {10, 0.70 /*random antara 0.5 sampai 0.7*/, 0.50}
};

Item demonSword = {
    "Pedang Iblis",
    SWORD,
    0.30, // sudah pasti diperoleh jika ikut quest membantu desa
    8,
    0,
    {40, 0.30 /*sekitar 0.3 - 0.5 */, 0.40}
};

Item armor1 = {
    "Armor Level 1",
    ARMOR,
    1, // setelah goblin 1
    0,0, {},
    {5, 0}
};

Item armor2 = {
    "Armor Level 2",
    ARMOR,
    1, // setelah goblin 2
    0,0, {},
    {10, 2}
};

Item armor3 = {
    "Armor Level 3",
    ARMOR,
    1, // setelah goblin 2
    0,0, {},
    {15, 15}
};

Item potionHPAddition = {
    "Ramuan penambah kapasitas HP",
    POTION,
    0.20,
    0,0,
    {},
    {},
    {20}
};

Item potionHPRecovery = {
    "Ramuan pemulih HP",
    POTION,
    0.30,
    0,0,
    {},
    {},
    {0,0,false,true}
};

Item potionHPRegeneration = {
    "Ramuan penambah regenerasi HP",
    POTION,
    0,0,
    {}, {},
    {0, 5 /*Random dari 4 sampai 7 HARUSNYA*/}
};

Item potionDamage = {
    "Ramuan peningkat damage",
    POTION,
    0.30, 0,0,
    {},
    {},
    {0,0,true,false, 20/*acak dari 10-20*/, 10}
};

Item potionEnergy {
    "Ramuan peningkat kapasitas energi",
    POTION,
    0.35,
    0,0,
    {},{},
    {0,0,false,false,0,0,3}
};

Item accessoriesNecklace {
    "Kalung suci",
    ACCESSORIES,
    0.20,
    0,0,
    {},
    {5},
    {0,5,false, false, 0,0,0,5}
};
void attack(Entity& attacker, Entity& attacked) {

}

void clearTerminal() {
    #ifdef _WIN32
        system("cls");
    #else 
        system("clear");
    #endif
}


void launchGame() {
    cout << "Mulai permainan?" << endl;
    cout << "Ketuk enter untuk memulai permainan...";
    cin.get();
}

void storyBackground() {
    clearTerminal();
    cout << "Terdapat kerajaan bernama valoria...(enter untuk lanjut)";
    cin.get();
    cout << "Akhir-akhir ini, kerajaan valoria menghadapi banyak masalah. Salah satunya adalah kemunculan mahluk asing yg sering mengacaukan kerajaan...";
    cin.get();
    cout << "Monster-monster tersebut sering mengganggu masyarakat. Walaupun prajurit sudah dikerahkan, kemunculannya tidak pernah berhenti...";
    cin.get();
    cout << "\nTibalah masanya dimana monster-monster mulai mengganggu kehidupan para bangsawan...";
    cin.get();
    cout << "Pada malam hari, monster datang ke istana dan menculik sang puteri raja...";
    cin.get();
    cout << "\n\nAnda diperintahkan oleh Raja untuk menyelamatkan sang puteri!" << endl;
    cin.get();
}

void fightMode() {
    bool isFighting = true;
    while(isFighting) {
        clearTerminal();

    }
}

enum GameState{
    MAIN_MENU,
    EQUIPMENT_MENU,
    INVENTORY_MENU,
    FIGHT,
    STORY,
};

GameState gameState;

int mainMenu() {
    int choice;
    cout << "===== MENU UTAMA GAME =====" << endl;
    cout << "[1] Atur equipment" << endl;
    cout << "[2] Lihat inventory" << endl;
    cout << "[3] Lihat atribut/stats" << endl;
    cout << "[4] Lanjutkan game" << endl << endl;
    cout << "Pilih : ";
    cin >> choice;
    choice = (cin.fail()) ? 0 : choice; // 0 adalah kode untuk error
    return choice;
}

int update() {
    int mainMenuChoice = -1; // -1 adalah kode untuk tidak ada (atau null)
    switch(gameState) {
        case MAIN_MENU:
            mainMenuChoice = mainMenu();
            break;
        case EQUIPMENT_MENU:
            break;
        case INVENTORY_MENU:
            break;
        case FIGHT:
            break;
        case STORY:
            break;
    }

    switch(mainMenuChoice) {
        case -1:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 0:
        default:
            cout << "Mungkin anda salah input" << endl;
            break;
    }
    return 1;
}



int main() {
    launchGame();
    gameState = STORY;
    storyBackground();

    gameState = MAIN_MENU;
    int isPlaying = 1;
    while(isPlaying) {
        clearTerminal();

        isPlaying = update();
    }

    cin.get();
    return 0;
}