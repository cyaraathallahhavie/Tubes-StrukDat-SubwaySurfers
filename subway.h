#ifndef SUBWAY_H_INCLUDED
#define SUBWAY_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct OutfitNode *addressOutfit;
typedef struct CharacterNode *addressChar;
typedef struct PowerUpNode *addressPowerUp;

struct OutfitNode {
    string idOutfit;
    string namaOutfit;
    string kategori;
    int bonusMultiplier;
    bool isEquipped;
    addressOutfit next;
};

struct CharacterNode {
    string idChar;
    string namaChar;
    bool isActive;
    addressOutfit firstOutfit;
    addressChar next;
};

struct RosterList {
    addressChar first;
};

struct PowerUpNode {
    string namaPowerUp;
    int sisaDurasi;
    int bonusMultiplier;
    addressPowerUp next;
};

struct PowerUpStack {
    addressPowerUp top;
};

void createRoster(RosterList &L);
addressChar allocateCharacter(string id, string nama);
addressOutfit allocateOutfit(string id, string nama, string kategori, int bonus);
addressChar findCharacter(RosterList L, string idChar);
void insertCharacter(RosterList &L, string id, string nama);
void insertOutfit(RosterList &L, string idChar, string idOut, string namaOut, string kategori, int bonus);
void deleteOutfit(RosterList &L, string idChar, string idOut);
void showAllRoster(RosterList L);

void createStack(PowerUpStack &S);
bool isStackEmpty(PowerUpStack S);
addressPowerUp allocatePowerUp(string nama, int durasi, int bonus);
void pushPowerUp(PowerUpStack &S, string nama, int durasi, int bonus);
void popPowerUp(PowerUpStack &S);
void showActivePowerUps(PowerUpStack S);

void equipCharacterAndOutfit(RosterList &L, string idChar, string idOut);
int countCharacterItems(RosterList L, string idChar);
int calculateTotalMultiplier(RosterList L, PowerUpStack S);
void simulateRun(RosterList L, PowerUpStack &S, int detikLari, int &totalSkor);
void seedInitialData(RosterList &L, PowerUpStack &S);

#endif // SUBWAY_H_INCLUDED
