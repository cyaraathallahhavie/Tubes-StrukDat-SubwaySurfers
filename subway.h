#ifndef SUBWAY_H_INCLUDED
#define SUBWAY_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elmOutfit *adrOutfit;
typedef struct elmKarakter *adrKarakter;
typedef struct elmPowerUp *adrPowerUp;

struct elmOutfit {
    string id;
    string nama;
    string kategori;
    int bonus;
    bool dipakai;
    adrOutfit next;
};

struct elmKarakter {
    string id;
    string nama;
    bool aktif;
    adrOutfit firstOutfit;
    adrKarakter next;
};

struct RosterList {
    adrKarakter first;
};

struct elmPowerUp {
    string nama;
    int durasi;
    int bonus;
    adrPowerUp next;
};

struct PowerUpStack {
    adrPowerUp top;
};


void createRoster(RosterList &L);
adrKarakter allocateCharacter(string id, string nama);
adrOutfit allocateOutfit(string id, string nama, string kategori, int bonus);
adrKarakter findCharacter(RosterList L, string idKarakter);
void insertCharacter(RosterList &L, string id, string nama);
void insertOutfit(RosterList &L, string idKarakter, string idOutfit, string nama, string kategori, int bonus);
void deleteOutfit(RosterList &L, string idKarakter, string idOutfit);
void showAllRoster(RosterList L);
void createStack(PowerUpStack &S);
bool isStackEmpty(PowerUpStack S);
adrPowerUp allocatePowerUp(string nama, int durasi, int bonus);
void pushPowerUp(PowerUpStack &S, string nama, int durasi, int bonus);
void popPowerUp(PowerUpStack &S);
void showActivePowerUps(PowerUpStack S);
void equipCharacterAndOutfit(RosterList &L, string idKarakter, string idOutfit);
int countCharacterItems(RosterList L, string idKarakter);
int calculateTotalMultiplier(RosterList L, PowerUpStack S);
void simulateRun(RosterList L, PowerUpStack &S, int detik, int &skor);
void seedInitialData(RosterList &L, PowerUpStack &S);

#endif // SUBWAY_H_INCLUDED
