#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>
#include <array>
#include <cassert>
#include <limits>
#include <ctime>
#include <cmath>
using namespace std;


// UTILITY
// mehgapus karakter tersisa di buffer
void cinIgnore() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// digunakan setelah melakukan pengecekan cin.fail()
void cinClear() {
    cin.clear();
    cinIgnore();
}

void tapEnterToContinue() {
    if(cin.fail()) {
        cin.clear();
    }
    cinIgnore();
    cin.get();
}


// CORE
enum ItemType {
    SWORD,
    ARMOR,
    POTION,
    ACCESSORIES
};
struct ItemAttackAttribute{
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
    unsigned int damageAddition = 0; // hanya berlangsung dalam perang. 
    unsigned int hpReductionWhenDamageAdded = 0;
    unsigned int energyAddition = 0; // berlangsung untuk seterusnya
    unsigned int energyRegeneration = 0;
    bool isMaxHPAdded = false;
};
struct Item {
    string name = "";
    ItemType type;
    float chanceToBeFound = 0;
    unsigned int energyUsage = 0;
    // damage atribute
    ItemAttackAttribute attack;
    // defense
    ItemDefenseAttribute defense;
    // efek
    ItemEffectAttribute effect;
};

struct Equipment{
    Item sword = {};
    Item armor = {};
    vector<Item> accessories = {};
};

struct Inventory{
    vector<Item> sword = {};
    vector<Item> armor = {};
    vector<Item> accessories = {};
    vector<Item> potion = {};
};

enum EntityType {
    PLAYER,
    GOBLIN,
    MINION
};

struct Entity {
    string name;
    EntityType type;
    int maxHP= 0;
    int HP = 0;
    int energy = 0;
    int maxEnergy = 0;
    int energyUsage = 0;
    int damage = 0;
    int HPRegeneration = 0;
    int energiRegeneration = 0;
    float criticalChance = 0;
    float criticalDamage = 0;
    int damageReduction = 0;
    int damageReductionInDefenseMode = 0;
    Equipment equipment; //UNTUK SEMENTARA, equipment hanya fitur untuk player.
    Inventory inventory;
    int hpAdditionAfterFight = 0;
};

Item sword1 = {
    "Pedang Level 1",
    SWORD,
    0, // sudah langsung diperoleh pemain
    3,
    {7, 0.20, 0.20}
};

Item sword2 = {
    "Pedang Level 2",
    SWORD,
    0.2, // langsung diperoleh pemain setelah melawan goblin 2
    4,
    {12, 0.40, 0.40}
};

Item sword3 = {
    "Pedang Level 3",
    SWORD,
    0.15, // langsung diperoleh pemain setelah melawan goblin 3
    5,
    {10, 0.70 /*random antara 0.5 sampai 0.7*/, 0.50}
};

Item demonSword = {
    "Pedang Iblis",
    SWORD,
    0.10, // sudah pasti diperoleh jika ikut quest membantu desa
    8,
    {40, 0.30 /*sekitar 0.3 - 0.5 */, 0.40}
};

Item armor1 = {
    "Armor Level 1",
    ARMOR,
    0.2, // setelah goblin 1
    0, {},
    {5, 0}
};

Item armor2 = {
    "Armor Level 2",
    ARMOR,
    0.17, // setelah goblin 2
    0, {},
    {10, 2}
};

Item armor3 = {
    "Armor Level 3",
    ARMOR,
    0.13, // setelah goblin 2
    0, {},
    {15, 15}
};

Item potionHPCapacityAddition = {
    "Ramuan penambah kapasitas HP",
    POTION,
    0.35,
    0,
    {},
    {},
    {
        20,
        .isMaxHPAdded = true
    }
};


Item potionHealing = {
    "Ramuan pemulih HP",
    POTION,
    0.55,
    0,
    {},
    {},
    {
        20,
    }
};

Item potionHPRecovery = {
    "Ramuan pemulih HP",
    POTION,
    0.30,
    0,
    {},
    {},
    {0,0,false,true}
};

Item potionHPRegeneration = {
    "Ramuan penambah regenerasi HP",
    POTION,
    0.35,0,
    {}, {},
    {0, 5 /*Random dari 4 sampai 7 HARUSNYA*/}
};

Item potionDamage = {
    "Ramuan peningkat damage",
    POTION,
    0.25, 0,
    {},
    {},
    {0,0,true,false, 20/*acak dari 10-20*/, 10}
};

Item potionEnergy = {
    "Ramuan peningkat kapasitas energi",
    POTION,
    0.45,
    0,
    {},{},
    {0,0,false,false,0,0,3}
};

Item accessoriesSacredNecklace = {
    "Kalung suci",
    ACCESSORIES,
    0.40,
    0,
    {},
    {5},
    {0,5,false, false, 0,0,0,5}
};

vector<Item> itemsAvailableOnGame = {
    sword1, sword2, sword3, demonSword,
    armor1, armor2, armor3,
    potionHPCapacityAddition, potionHealing, potionHPRecovery, potionHPRegeneration, potionDamage, potionEnergy,
    accessoriesSacredNecklace
};

vector<Item> itemsOneTimeGet = {
    demonSword, accessoriesSacredNecklace
};

void addEntityHP(Entity& entity, int HP) {
    entity.HP += HP;
    entity.HP = (entity.HP <= entity.maxHP) ? entity.HP : entity.maxHP;
}

void addEntityEnergy(Entity& entity, int energy) {
    entity.energy += energy;
    entity.energy = (entity.energy <= entity.maxEnergy) ? entity.energy : entity.maxEnergy;
}

void addEntityDamageReduction(Entity& entity, int damageReduction){
    entity.damageReduction += damageReduction;
}

bool isEnergyEnough(Entity& entity) {
    return entity.energy >= entity.energyUsage;
}

int calculateDamageReduction(int damage, int damageReduction) {
    if(damage >= damageReduction)
        return damageReduction;
    else {
        return damage;
    }
}


float calculateDamage(Entity& attacker) {
    float damage;
    float criticalDamage = 0;
    bool isDamageCritical = ((rand() % 100 + 1) < attacker.criticalChance * 100) ? true : false; 
    if(isDamageCritical){
        float criticalDamagePercentage = attacker.criticalDamage + ((rand() % 20 + 1) - 5)/100.0;
        criticalDamage = round(attacker.damage * criticalDamagePercentage);
        cout << "[" << attacker.name << "] " << "Critical Damage: " << "+" << criticalDamage << endl;

    }
    damage = attacker.damage + criticalDamage;
    return damage;
}

bool calculateWetherEnemyAttackOrNot(Entity& enemy) {
    const int attackChance = 70;
    int random = (rand() % 100 + 1);
    if(!isEnergyEnough(enemy)){
        return false;
    }
    if(enemy.damageReduction <= 0){
        return true;
    }
    return attackChance >= random;
}

void defense(Entity& entity) {
    addEntityEnergy(entity, entity.energiRegeneration);
    cout << "[" << entity.name << "] " << "BERTAHAN!" << endl;
}

void attack(Entity& attacker, Entity& attacked) {
    if(isEnergyEnough(attacker)){
        int damage = calculateDamage(attacker);
        damage -= calculateDamageReduction(damage, attacked.damageReduction);
        attacked.HP -= damage;
        attacker.energy -= attacker.energyUsage;
        cout << "[" << attacker.name << "] " << "Damage: " << damage << endl;
    } else { // Sengaja ditambahkan walaupun ada mekanisme dari luar function. Ini untuk jaga-jaga kalau saya lalai atau lupa
        cout << "[" << attacker.name << "] " << "BERTAHAN! Energi tidak cukup" << endl;
    }
}



void regeneration(Entity& entity) {
    addEntityHP(entity, entity.HPRegeneration);
}

Entity player = {
    "player",
    PLAYER,
    100,
    100,
    20,
    20,
    0,
    5,
    5,
    5,
    0.10,
    0,
    0,
    .hpAdditionAfterFight = 20
};

Entity goblin1 = {
    "goblin 1",
    GOBLIN,
    30,
    30,
    20,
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
    40,
    24,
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
    30,
    20,
    20,
    7,
    45,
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
    60,
    30,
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
    120,
    30,
    30,
    5,
    40,
    10,
    5,
    0.05,
    0.10
};

void clearTerminal() {
    #ifdef _WIN32
        system("cls");
    #else 
        system("clear");
    #endif
}

void gameLose() {
    clearTerminal();
    cout << "Sayang sekali, sang pejuang kalah dalam pertarungan..." << endl << endl;
    cout << "ANDA KALAH" << endl;
    tapEnterToContinue();
    exit(0);
}

enum GameState{
    MAIN_MENU,
    EQUIPMENT_MENU,
    INVENTORY_MENU,
    SHOW_ITEM_EFFECT,
    SHOW_STATS,
    FIGHT,
    STORY,
};

GameState gameState;

void changeGameState(GameState state){
    gameState = state;
}

void applyAttributeOfItem(Entity& entity, Item item) {
    switch(item.type) {
        case SWORD:
            entity.energyUsage = item.energyUsage;
            entity.damage = item.attack.damage;
            entity.criticalChance = item.attack.criticalChance;
            entity.criticalDamage = item.attack.criticalDamage;
            break;
        case ARMOR:
            entity.damageReduction = item.defense.damageReduction;
            entity.damageReductionInDefenseMode = item.defense.defModeDamageReductionAddition;
            break;
        case POTION:
            entity.HP = (item.effect.isRecoverAllHP) ? entity.maxHP : entity.HP;
            addEntityHP(entity, item.effect.hpAddition);
            if(item.effect.isMaxHPAdded) {
                entity.maxHP += item.effect.hpAddition; 
            }
            addEntityHP(entity, item.effect.hpAddition);
            entity.HPRegeneration += item.effect.hpRegeneration;
            entity.damage += item.effect.damageAddition;
            entity.maxEnergy += item.effect.energyAddition;
            addEntityEnergy(entity, item.effect.energyAddition);
            entity.energiRegeneration += item.effect.energyRegeneration;
            break;
        case ACCESSORIES:
            entity.maxEnergy += item.effect.energyAddition;
            entity.energiRegeneration += item.effect.energyRegeneration;
            addEntityDamageReduction(entity, item.defense.damageReduction);
            entity.HPRegeneration += item.effect.hpRegeneration;
            entity.criticalDamage += item.attack.criticalDamage;
            entity.criticalChance += item.attack.criticalChance;
            entity.maxHP += item.effect.hpAddition;
            break;
    }
}

void removeItemFromInventory(Entity& entity, Item item) {
    if(item.type == ACCESSORIES) return; // Aksesoris langsung ada di equipment. Tidak mungkin ada di inventory
    // Hapus item dari inventory
    int position  = -1;
    vector<Item>& inventory = (item.type == SWORD) ? entity.inventory.sword : (item.type == ARMOR) ? entity.inventory.armor : entity.inventory.potion;
    for(int i = 0; i < inventory.size(); i++) {
        if(inventory[i].name == item.name) {
            position = i;
            break;
        }
    }
    if(position != -1)
        inventory.erase(inventory.begin() + position);
}

void useEquipment(Entity& entity, Item item){
    // CACAT KODE SEMENTARA [Perbaiki jika sempat]: Setiap pergantian equipment, peralatan yg terpakai tidak dikembalikan ke inventory.
    switch(item.type) {
        case SWORD: {
            // Gunakan item
            entity.equipment.sword = item;
            break;
        }
        case ARMOR:{
            entity.equipment.armor = item;
            break;
        }
        case POTION:
            break;
        case ACCESSORIES:{ //PERILAKU KHUSUS ACCESSORIES: Langsung terpakai di equipment
                          //JIKA SEMPAT, equipment accessories akan dibatasi sejumlah N
            entity.equipment.accessories.push_back(item);
            break;
        }        
    }
    applyAttributeOfItem(entity, item);
    removeItemFromInventory(entity, item);
}  

void addItemToInventory(Entity& entity, Item item){
    switch(item.type) {
        case SWORD:
            entity.inventory.sword.push_back(item);
            break;
        case ARMOR:
            entity.inventory.armor.push_back(item);
            break;
        case POTION:
            entity.inventory.potion.push_back(item);
            break;
        case ACCESSORIES:
            useEquipment(entity, item); // khusus aksesoris, langsung dipakai.
            break;
    }
}

void showEntityStats(string title, Entity& entity);

void setUpPlayer() {
    useEquipment(player, sword1);
}

void launchGame() {
    cout << "Mulai permainan?" << endl;
    cout << "Ketuk enter untuk memulai permainan...";
    tapEnterToContinue();
    setUpPlayer();
}

enum StoryLine {
    BACKGROUND,
    GOBLIN_1,
    GOBLIN_2,
    GOBLIN_3,
    GOBLIN_4,
    QUEST_1, // MEMBANTU DESA yg diserang [JIKA MASIH SEMPAT AKAN DIBUAT]
    BOSS,
    ENDING
};
StoryLine storyLine;

void changeStoryLine(StoryLine line) {
    storyLine = line;
}

void storyBackground() {
    clearTerminal();
    cout << "Terdapat kerajaan bernama valoria...(enter untuk lanjut)";
    tapEnterToContinue();
    cout << "Akhir-akhir ini, kerajaan valoria menghadapi banyak masalah. Salah satunya adalah kemunculan mahluk asing yg sering mengacaukan kerajaan...";
    tapEnterToContinue();
    cout << "Monster-monster tersebut sering mengganggu masyarakat. Walaupun prajurit sudah dikerahkan, kemunculannya tidak pernah berhenti...";
    tapEnterToContinue();
    cout << "\nTibalah masanya dimana monster-monster mulai mengganggu kehidupan para bangsawan...";
    tapEnterToContinue();
    cout << "Pada malam hari, monster datang ke istana dan menculik sang puteri raja...";
    tapEnterToContinue();
    cout << "\n\nAnda diperintahkan oleh Raja untuk menyelamatkan sang puteri!" << endl;
    tapEnterToContinue();
    changeGameState(MAIN_MENU);
}
void storyGoblin1() {
    clearTerminal();
    cout << "Sang kesatria mulai mengejar monster penculik tersebut...";
    tapEnterToContinue();
    cout << "Ketika ia mulai mendekatinya, muncul goblin yang menghadang...";
    tapEnterToContinue();
    cout << "Ternyata, monster tersebut memerintahkan para goblin untuk menyerang mu!";
    tapEnterToContinue();
    cout << "HADAPI!";
    tapEnterToContinue();
}

void storyGoblin2() {
    clearTerminal();
    cout << "Setelah melawan goblin pertama, ia langsung mengejar monster penculik.";
    tapEnterToContinue();
    cout << "Dalam perjalanan, ia melihat bahwa utusan monster tersebut sudah menunggunya.";
    tapEnterToContinue();
    cout << "Kesatria: \"Akan ku hadapi!\"";
    tapEnterToContinue();
}

void storyGoblin3() {
    clearTerminal();
    cout << "Tepat setelah anda mengalahkan goblin tersebut, goblin ketiga muncul";
    tapEnterToContinue();
    cout << "Anda harus mengalahkannya. \nBerhati-hatilah, tampaknya lawan anda sedikit berbeda.";
    tapEnterToContinue();
    cout << "TIPS: Perhatikan bahwa dia rentan, namun serangannya mematikan.";
    tapEnterToContinue();
}

void storyGoblin4() {
    clearTerminal();
    cout << "Anda mengejar penculik tersebut dan dihadang lagi oleh monster keempat";
    tapEnterToContinue();
}

void storyBoss() {
    clearTerminal();
    cout << "Anda mengejar penculik tersebut.";
    tapEnterToContinue();
    cout << "Kini, anda telah berhadapan langsung dengan monster penculik puteri raja";
    tapEnterToContinue();
    cout << "Dia adalah monster yg tangguh. \nDia kuat, tangkas, dan daya tahannya kuat";
    tapEnterToContinue();
    cout << "Kesatria: \"Sampai kapanpun, aku tidak akan pernah gentar. Aku akan menghadapinya!\"";
    tapEnterToContinue();
}
void endStory() {
    clearTerminal();
    cout << "==============" << endl;
    cout << "    MENANG" << endl;
    cout << "==============" << endl;
    cout << "Anda berhasil mengalahkan penculik dan mendapatkan kembali puteri Raja" << endl << endl;
    cout << "Tekan enter untuk mengakhiri permainan...";
    tapEnterToContinue();
    exit(0);
}
void storyMode() {
    switch(storyLine){
        case BACKGROUND: {
            storyBackground();
            changeStoryLine(GOBLIN_1);
            break;
        }
        case GOBLIN_1: {
            storyGoblin1();
            changeGameState(FIGHT);
            break;
        }
        case GOBLIN_2: {
            storyGoblin2();
            changeGameState(FIGHT);
            break;
        }
        case GOBLIN_3: {
            storyGoblin3();
            changeGameState(FIGHT);
            break;
        }
        case GOBLIN_4: {
            storyGoblin4();
            changeGameState(FIGHT);
            break;
        }
        case BOSS: {
            storyBoss();
            changeGameState(FIGHT);
            break;
        }
        case ENDING: {
            endStory();
            exit(0);
            break;
        }
    }
}

int fightMenu() {
    int choice;
    cout << "====== MENU ======" << endl;
    cout << "[1] Serang" << endl;
    cout << "[2] Bertahan" << endl;
    cout << "[3] Menyerah" << endl;
    cout << "pilih: ";
    cin >> choice;
    if(cin.fail() || choice > 3 ||choice < 1 ) {
        choice = 0;
        cinClear();
    }
    return choice;
}

// formula probabilitas item didapatkan
float isItemCollectedAfterWar(Item& item) {
    return (rand() % 100 + 1 <= item.chanceToBeFound * 100);
}

vector<Item> itemsCollectedAfterFight() {
    vector<Item> itemsCollected = {};
    for(int i = 0; i < itemsAvailableOnGame.size(); i++) {
        Item item = itemsAvailableOnGame[i];
        if(isItemCollectedAfterWar(item))
            itemsCollected.push_back(item);
    }
    return itemsCollected;
}

void fightWin(){
    clearTerminal();
    // kalkulasi perolehan item
    vector<Item> itemsCollected = itemsCollectedAfterFight();
    // kalkulasi perolehan wajib 
    const int addEnergy = 10;
    addEntityHP(player, player.hpAdditionAfterFight);
    addEntityEnergy(player, addEnergy);
    switch(storyLine){
        case GOBLIN_1:{
            itemsCollected.push_back(armor1);
            break;
        }
        case GOBLIN_2: {
            itemsCollected.push_back(sword2);
            itemsCollected.push_back(armor2);
            break;
        }
        case GOBLIN_3: {
            itemsCollected.push_back(sword3);
            break;
        }
        case GOBLIN_4: {
            itemsCollected.push_back(armor3);
            break;
        }
        case QUEST_1: {
            itemsCollected.push_back(demonSword);
            break;
        }
        case BOSS: {
            break;
        }
        default:
            break;
    }
    // interface kemenangan
    cout << "====== MENANG ======" << endl;
    cout << "Anda berhasil mengalahkan musuh" << endl << endl;
    cout << "====== HASIL ======" << endl;
    cout << "[HP] +" << player.hpAdditionAfterFight << endl;
    cout << "[ENERGI] +" << addEnergy << endl;
    for(int i = 0; i < itemsCollected.size(); i++) {
        Item item = itemsCollected[i];
        switch(item.type) {
            case SWORD:{
                cout << "[" << "PEDANG" << "] ";
                break;
            }
            case ARMOR: {
                cout << "[" << "ARMOR" << "] ";
                break;
            }
            case POTION: {
                cout << "[" << "RAMUAN" << "] ";
                break;
            }
            case ACCESSORIES: {
                cout << "[" << "AKSESORIS" << "] ";
                break;
            }

        }
        cout << item.name << endl;
        addItemToInventory(player, item);
        for(int j = 0; j < itemsOneTimeGet.size(); j++) {
            Item item2 = itemsOneTimeGet[j];
            if(item.name == item2.name){
                itemsOneTimeGet.erase(itemsOneTimeGet.begin() + j);
                j--;
            }
        }
    }

}

void fightMode() {
    Entity enemy;
    switch(storyLine){
        case GOBLIN_1: {
            enemy = goblin1;
            break;
        }
        case GOBLIN_2: {
            enemy = goblin2;
            break;
        }
        case GOBLIN_3: {
            enemy = goblin3;
            break;
        }
        case GOBLIN_4: {
            enemy = goblin4;
            break;
        }
        case BOSS: {
            enemy = finalBoss;
            break;
        }
        default: {
            cout << "ERROR: Ada kesalahan. tidak ada skenario pertarungan di sini." << endl;
            exit(1);
        }
    }
    bool isFighting = true;
    while(isFighting) {
        int choice;

        clearTerminal();
        showEntityStats("PEMAIN", player);
        cout << endl;
        showEntityStats("MUSUH", enemy);
        cout << endl;
        choice = fightMenu();
        cout << "=== HASIL KEPUTUSAN ===" << endl;

        // giliran player
        switch(choice) {
            case 1: {
                if(isEnergyEnough(player)){
                    attack(player, enemy);
                }
                else  {
                    cout << "Energi tidak cukup...";
                    tapEnterToContinue();
                    continue;
                }
                break;
            } 
            case 2: {
                defense(player);
                break;
            }
            case 3: {
                isFighting = false;
                changeGameState(MAIN_MENU);
                return;
            }
            default: {
                cout << "ERROR: Mungkin ada kesalahan input\nTekan enter untuk memilih ulang..." << endl;
                tapEnterToContinue();
                continue;
                break;
            }
        }
        // giliran musuh
        bool isEntityAttackPlayer = calculateWetherEnemyAttackOrNot(enemy);
        if(isEntityAttackPlayer) {
            // Implementasi konsep damage reduction di fase bertahan
            int damageReduction = (choice == 2) ? calculateDamageReduction(enemy.damage, player.damageReductionInDefenseMode) : 0;
            addEntityDamageReduction(player, damageReduction);
            attack(enemy, player);
            addEntityDamageReduction(player, -damageReduction); // kembalikan ke semula
        } else{
            defense(enemy);
        }
        // cek kondisi entity
        if(player.HP <= 0) {
            // KALAH TOTAL
            gameLose(); // otomatis keluar dari game
        }
        if(enemy.HP <= 0) {
            // MENANG
            isFighting = false;
            break;
        }
        tapEnterToContinue();
    }
    // SHOW RESULT dan bonus item.
    fightWin();
    tapEnterToContinue();

    switch(storyLine) {
        case GOBLIN_1: {
            changeStoryLine(GOBLIN_2);
            break;
        }
        case GOBLIN_2: {
            changeStoryLine(GOBLIN_3);
            break;
        }
        case GOBLIN_3: {
            changeStoryLine(GOBLIN_4);
            break;
        }
        case GOBLIN_4: {
            changeStoryLine(BOSS);
            break;
        }
        case BOSS: {
            changeStoryLine(ENDING);
            break;
        }
    }
    changeGameState(MAIN_MENU);
    changeGameState((storyLine == ENDING) ? STORY : gameState);
}


int mainMenu() {
    int choice;
    cout << "===== MENU UTAMA GAME =====" << endl;
    cout << "[1] Atur equipment" << endl;
    cout << "[2] Lihat inventory" << endl;
    cout << "[3] Lihat efek item" << endl;
    cout << "[4] Lihat atribut/stats" << endl;
    cout << "[5] Lanjutkan game" << endl << endl;
    cout << "Pilih : ";
    cin >> choice;
    choice = (cin.fail()) ? 0 : choice; // 0 adalah kode untuk error
    cinClear();
    return choice;
}


void setEquipmentMenu() {
    unsigned short int choice;
    while(true) {
        while(true){
            clearTerminal();
            cout << "===== EQUIPMENT =====" << endl;
            cout << "[PEDANG] " << player.equipment.sword.name << endl;
            cout << "[ARMOR] " << player.equipment.armor.name << endl;
            for(Item item: player.equipment.accessories) {
                cout << "[AKSESORIS] " << item.name << endl;
            }
            cout << "=====================" << endl;
            cout << "[0] Kembali ke main menu" << endl;
            cout << "[1] Ganti Pedang" << endl;
            cout << "[2] Ganti armor" << endl;
            cout << "Pilihan: " << endl;
            cin >> choice;
            if(!cin.fail() && choice <= 2 && choice >= 0)
                break;
            choice = 0; // kalau cin.fail(), sistem menganggap player memilih kembali
            cinClear();
        }

        clearTerminal();
        if(choice == 1) {
            unsigned int choiceSword = 0;
            cout << "====== PEDANG ======" << endl;
            cout << "[0] Kembali" << endl;
            for(int i = 0; i < player.inventory.sword.size(); i++) {
                cout << "[" << i + 1 /*HATI-HATI, ini berkaitan dengan nomor opsi di menu*/ << "]" << " " << player.inventory.sword[i].name << endl;
            }
            
            cout << "Ganti dengan : ";
            cin >> choiceSword;
            
            if(cin.fail() || 1 > choiceSword || player.inventory.sword.size() /*HATI-HATI, ini berkaitan dengan nomor opsi di menu*/ < choiceSword) {
                cinClear();
                continue;
            }
            
            useEquipment(player, player.inventory.sword[choiceSword - 1 /*HATI-HATI, ini berkaitan dengan nomor opsi di menu*/]);

        } else if (choice == 2) {
            unsigned int choiceArmor = 0;
            cout << "====== ARMOR ======" << endl;
            cout << "[0] Kembali" << endl;
            for(int i = 0; i < player.inventory.armor.size(); i++) {
                cout << "[" << i + 1 /*HATI-HATI, ini berkaitan dengan nomor opsi di menu*/ << "]" << " " << player.inventory.armor[i].name << endl;
            }
           
            cout << "Ganti dengan : ";
            cin >> choiceArmor;
            if(cin.fail() || 1 > choiceArmor || player.inventory.armor.size() /*HATI-HATI, ini berkaitan dengan nomor opsi di menu*/< choiceArmor) {
                cinClear();
                continue;
            }
            
            useEquipment(player, player.inventory.armor[choiceArmor - 1 /*HATI-HATI, ini berkaitan dengan nomor opsi di menu*/]);
        } else{
            changeGameState(MAIN_MENU);
            break;
        }
    }
}

int potionMenu() {
    unsigned int choice;
    cout << "======= RAMUAN ======" << endl;
    cout << "[0] Kembali" << endl;
    for(int i = 0; i < player.inventory.potion.size(); i++) {
        Item item = player.inventory.potion[i];
        cout << "[" << i + 1 << "] " << item.name << endl;
    }
    cout << "Pilih: ";
    cin >> choice;
    if(cin.fail() || choice > player.inventory.potion.size()) {
        cinClear();
        return 1;
    }
    if(choice == 0) {
        return 0;
    }
    int index = choice - 1;
    useEquipment(player, player.inventory.potion[index]);
    return 1;
}

void inventoryMenu() {
    unsigned short int choice = 0;
    while(true) {
        while(true){
            clearTerminal();
            cout << "===== INVENTORY =====" << endl;
            for(Item item: player.inventory.sword) {
                cout << "[PEDANG] " << item.name << endl;
            }
            for(Item item: player.inventory.armor) {
                cout << "[ARMOR] " << item.name << endl;
            }
            for(Item item: player.inventory.potion) {
                cout << "[RAMUAN] " << item.name << endl;
            }
            for(Item item: player.inventory.accessories) {
                cout << "[AKSESORIS] " << item.name << endl;
            }
            cout << "=====================" << endl;
            cout << "[0] Kembali ke main menu" << endl;
            cout << "[1] Gunakan Ramuan" << endl;
            cout << "Pilihan: " << endl;
            cin >> choice;
            if(!cin.fail() && choice >=0 && choice <= 1){
                break;
            }
            cinClear();
            choice = 0;
        }
        if(choice == 1) {
            int onPotionMenu = 1;
            while(onPotionMenu) {
                clearTerminal();
                onPotionMenu = potionMenu();
            }
            
            
        } else {
            changeGameState(MAIN_MENU);
            break;
        }
    }
}

void showEntityStats(string title, Entity& entity ) {
    cout << "==== STATUS " << title << " ====" << endl;
    cout << "JENIS - " << entity.name << endl;
    cout << "HP - " << entity.HP << "/" << entity.maxHP << endl;
    cout << "REGENERASI HP - " << entity.HPRegeneration << endl;
    cout << "ENERGI - " << entity.energy << "/" << entity.maxEnergy << endl;
    cout << "REGENERASI ENERGI - " << entity.energiRegeneration << endl;
    cout << "BIAYA ENERGI (Setiap memilih opsi menyerang) - " << entity.energyUsage << endl;
    cout << "DAMAGE - " << entity.damage << endl;
    cout << "CRIT. CHANCE - " << entity.criticalChance << endl;
    cout << "CRIT. DAMAGE - " << entity.criticalDamage << endl;
    cout << "DAMAGE REDUCTION - " << entity.damageReduction << endl;
    if(entity.damageReductionInDefenseMode != 0)
        cout << "DMG REDUCTION DEF MODE - " << entity.damageReductionInDefenseMode << endl;
}

void showItemEffectMenu() {
    clearTerminal();
    cout << "===== EFEK ATRIBUT =====" << endl;     
    if(player.equipment.sword.name != "") {
        Item item = player.equipment.sword;
        cout << "[" << item.name << "]" << endl;
        cout << "BIAYA ENERGI - " << item.energyUsage << endl;
        cout << "DAMAGE - " << item.attack.damage << endl;
        cout << "CRIT. CHANCE - " << item.attack.criticalChance << endl;
        cout << "CRIT. DAMAGE - " << item.attack.criticalDamage << endl;
        cout << endl;
    }
    for(Item item: player.inventory.sword) {
        cout << "[" << item.name << "]" << endl;
        cout << "BIAYA ENERGI - " << item.energyUsage << endl;
        cout << "DAMAGE - " << item.attack.damage << endl;
        cout << "CRIT. CHANCE - " << item.attack.criticalChance << endl;
        cout << "CRIT. DAMAGE - " << item.attack.criticalDamage << endl;
        cout << endl;
    }
    
    if(player.equipment.armor.name != "") {
        Item item = player.equipment.armor;
        cout << "[" << item.name << "]" << endl;
        cout << "BIAYA ENERGI - " << item.energyUsage << endl;
        cout << "DAMAGE REDUCTION - " << item.defense.damageReduction << endl;
        cout << "DAMAGE REDUCTION DEF MODE - +" << item.defense.defModeDamageReductionAddition << endl;
        cout << endl;
    }
    for(Item item: player.inventory.armor) {
        cout << "[" << item.name << "]" << endl;
        cout << "BIAYA ENERGI - " << item.energyUsage << endl;
        cout << "DAMAGE REDUCTION - " << item.defense.damageReduction << endl;
        cout << "DAMAGE REDUCTION DEF MODE - +" << item.defense.defModeDamageReductionAddition << endl;
        cout << endl;
    }
    for(Item item: player.inventory.potion) {
        cout << "[" << item.name << "]" << endl;
        if(item.attack.damage != 0)
            cout << "DAMAGE - " << item.attack.damage << endl;
        if(item.attack.criticalChance != 0)
            cout << "CRIT. CHANCE - " << item.attack.criticalChance << endl;
        if(item.attack.criticalDamage != 0)
            cout << "CRIT. DAMAGE - " << item.attack.criticalDamage << endl;
        if(item.defense.damageReduction != 0)
            cout << "DAMAGE REDUCTION - " << item.defense.damageReduction << endl;
        if(item.defense.defModeDamageReductionAddition != 0)
            cout << "DAMAGE REDUCTION DEF MODE - +" << item.defense.defModeDamageReductionAddition << endl;
        if(item.effect.hpAddition != 0)
            cout << "PENAMBAHAN HP +" << item.effect.hpAddition << endl;
        if(item.effect.isMaxHPAdded)
            cout << "PENAMBAHAN KAPASITAS HP +" << item.effect.hpAddition << endl;
        if(item.effect.hpRegeneration != 0)
            cout << "REGENERASI HP " << item.effect.hpRegeneration << endl;
        if(item.effect.isRecoverAllHP)
            cout << "MENGEMBALIKAN SELURUH HP " << endl;
        if(item.effect.damageAddition != 0)
            cout << "PENAMBAHAN DAMAGE " << item.effect.damageAddition << endl;
        if(item.effect.energyAddition != 0)
            cout << "PENAMBAHAN ENERGI " << item.effect.energyAddition << endl;
        if(item.effect.energyRegeneration != 0)
            cout << "REGENERASI ENERGY " << item.effect.energyRegeneration << endl;
        cout << endl;
    }
    for(Item item: player.equipment.accessories) {
        cout << "[" << item.name << "]" << endl;
        if(item.effect.hpAddition != 0)
            cout << "PENAMBAHAN HP +" << item.effect.hpAddition << endl;
        if(item.effect.hpRegeneration != 0)
            cout << "REGENERASI HP " << item.effect.hpRegeneration << endl;
        if(item.effect.damageAddition != 0)
            cout << "PENAMBAHAN DAMAGE " << item.effect.damageAddition << endl;
        if(item.effect.energyAddition != 0)
            cout << "PENAMBAHAN ENERGI " << item.effect.energyAddition << endl;
        if(item.effect.energyRegeneration != 0)
            cout << "REGENERASI ENERGY " << item.effect.energyRegeneration << endl;
        cout << endl;
    }
    cout << endl;
    cout << "=====================" << endl;
    cout << "Ketuk enter untuk kembali..." << endl;
    tapEnterToContinue();
    changeGameState(MAIN_MENU);
}



void update() {
    short int mainMenuChoice = -1; // -1 adalah kode untuk tidak ada (atau null)
    switch(gameState) {
        case MAIN_MENU:
            mainMenuChoice = mainMenu();
            break;
        case EQUIPMENT_MENU:
            setEquipmentMenu();
            break;
        case INVENTORY_MENU:
            inventoryMenu();
            break;
        case SHOW_ITEM_EFFECT:
            showItemEffectMenu();
            break;
        case SHOW_STATS:
            clearTerminal();
            showEntityStats("PEMAIN", player);
            cout << "Tekan enter untuk kembali...";
            tapEnterToContinue();
            changeGameState(MAIN_MENU);
            break;
        case FIGHT:
            fightMode();
            break;
        case STORY:
            storyMode();
            break;
    }

    switch(mainMenuChoice) {
        case -1:
            break;
        case 1:
            changeGameState(EQUIPMENT_MENU);
            break;
        case 2:
            changeGameState(INVENTORY_MENU);
            break;
        case 3:
            changeGameState(SHOW_ITEM_EFFECT);
            break;
        case 4:
            changeGameState(SHOW_STATS);
            break;
        case 5:
            changeGameState(STORY);
            break;
        case 0:
        default:
            cout << "Mungkin anda salah input" << endl;
            break;
    }
}

int main() {
    srand(time(NULL));

    launchGame();
    changeGameState(STORY); //STORY
    changeStoryLine(BACKGROUND); //BACKGROUND
    //PERHATIKAN. Permainan akan langsung berakhir ketika player sampai di EndStory() [Ada built-in function exit() untuk langsung mengakhiri] atau menekan tombol close
    // Penggunaan flag untuk mengakhiri jadi tidak terlalu berguna.
    while(true) {
        clearTerminal();
        update();
    }

    tapEnterToContinue();
    return 0;
}