#include <iostream>
#include <string>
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
    int energi;
    int energiUsage;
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

void attack(Entity& attacker, Entity& attacked) {

}

int update() {

}

int main() {
    int isPlaying = 1;
    while(isPlaying) {
        isPlaying = update();
    }
    return 0;
}