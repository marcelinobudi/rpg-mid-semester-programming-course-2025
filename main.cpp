#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

enum EntityType {
    HUMAN,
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
};

Entity player = {
    "player",
    HUMAN,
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
    bool isRecoverAllHP = false;
    unsigned int damageAddition = 0; // hanya berlangsung dalam perang. Selama damage addition > 0, efek regenrasi HP tak berlaku
    unsigned int hpReductionWhenDamageAdded = 0;
    unsigned int energyAddition = 0; // berlangsung untuk seterusnya
};
struct Item {
    string name;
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

Item sword1 = {
    "Sword Level 1",
    1, // sudah langsung diperoleh pemain
    3,
    0,
    {7, 0.20, 0.20}
};

void attack(Entity& attacker, Entity& attacked) {

}

void launchGame() {
    cout << "Mulai permainan?" << endl;
    cout << "Ketuk enter untuk memulai permainan...";
    cin.get();
}

void storyMode() {
    clearTerminal();
    cout << "";
}

int update() {
    return 0;
}

void clearTerminal() {
    #ifdef _WIN32
        system("cls");
    #else 
        system("clear");
    #endif
}

int main() {
    launchGame();
    int isPlaying = 1;
    while(isPlaying) {
        clearTerminal();

        isPlaying = update();
    }

    cin.get();
    return 0;
}