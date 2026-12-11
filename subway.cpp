#include "subway.h"


void createRoster(RosterList &L) {
    L.first = nullptr;
}

adrKarakter allocateCharacter(string id, string nama) {
    adrKarakter P = new elmKarakter;
    P->id = id;
    P->nama = nama;
    P->aktif = false;
    P->firstOutfit = nullptr;
    P->next = nullptr;
    return P;
}

adrOutfit allocateOutfit(string id, string nama, string kategori, int bonus) {
    adrOutfit P = new elmOutfit;
    P->id = id;
    P->nama = nama;
    P->kategori = kategori;
    P->bonus = bonus;
    P->dipakai = false;
    P->next = nullptr;
    return P;
}

adrKarakter findCharacter(RosterList L, string idKarakter) {
    adrKarakter P = L.first;
    while (P != nullptr) {
        if (P->id == idKarakter) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}
void insertCharacter(RosterList &L, string id, string nama) {
    if (findCharacter(L, id) != nullptr) {
        cout << "ID karakter sudah ada\n";
        return;
    }
    adrKarakter P = allocateCharacter(id, nama);
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrKarakter Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "Karakter " << nama << " ditambahkan\n";
}

void insertOutfit(RosterList &L, string idKarakter, string idOutfit, string nama, string kategori, int bonus) {
    adrKarakter K = findCharacter(L, idKarakter);
    if (K == nullptr) {
        cout << "Karakter " << idKarakter << " tidak ada\n";
        return;
    }

    adrKarakter tempK = L.first;
    while (tempK != nullptr) {
        adrOutfit tempO = tempK->firstOutfit;
        while (tempO != nullptr) {
            if (tempO->id == idOutfit) {
                cout << "ID outfit/hoverboard sudah ada\n";
                return;
            }
            tempO = tempO->next;
        }
        tempK = tempK->next;
    }

    adrOutfit P = allocateOutfit(idOutfit, nama, kategori, bonus);
    if (K->firstOutfit == nullptr) {
        K->firstOutfit = P;
    } else {
        adrOutfit Q = K->firstOutfit;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << kategori << " " << nama << " ditambahkan ke " << K->nama << "\n";
}

void deleteOutfit(RosterList &L, string idKarakter, string idOutfit) {
    adrKarakter K = findCharacter(L, idKarakter);
    if (K == nullptr || K->firstOutfit == nullptr) {
        cout << "Data tidak ada\n";
        return;
    }

    adrOutfit P = K->firstOutfit;
    adrOutfit prec = nullptr;
    while (P != nullptr && P->id != idOutfit) {
        prec = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Outfit/hoverboard tidak ada di karakter ini\n";
        return;
    }

    if (prec == nullptr) {
        K->firstOutfit = P->next;
    } else {
        prec->next = P->next;
    }
    cout << P->nama << " dihapus\n";
    delete P;
}

void showAllRoster(RosterList L) {
    if (L.first == nullptr) {
        cout << "Belum ada karakter\n";
        return;
    }
    cout << "\n=== DAFTAR KARAKTER ===\n";
    adrKarakter K = L.first;
    while (K != nullptr) {
        cout << K->id << " - " << K->nama;
        if (K->aktif) cout << " (aktif)";
        cout << "\n";

        adrOutfit O = K->firstOutfit;
        if (O == nullptr) {
            cout << "   belum punya outfit/hoverboard\n";
        }
        while (O != nullptr) {
            cout << "   " << O->id << " - " << O->nama
                 << " (" << O->kategori << ", +" << O->bonus << "x)";
            if (O->dipakai) cout << " dipakai";
            cout << "\n";
            O = O->next;
        }
        K = K->next;
    }
}



void createStack(PowerUpStack &S) {
    S.top = nullptr;
}

bool isStackEmpty(PowerUpStack S) {
    return S.top == nullptr;
}

adrPowerUp allocatePowerUp(string nama, int durasi, int bonus) {
    adrPowerUp P = new elmPowerUp;
    P->nama = nama;
    P->durasi = durasi;
    P->bonus = bonus;
    P->next = nullptr;
    return P;
}

void pushPowerUp(PowerUpStack &S, string nama, int durasi, int bonus) {
    adrPowerUp P = allocatePowerUp(nama, durasi, bonus);
    P->next = S.top;
    S.top = P;
    cout << "Power up " << nama << " aktif (" << durasi << " detik)\n";
}

void popPowerUp(PowerUpStack &S) {
    if (isStackEmpty(S)) {
        cout << "Tidak ada power up aktif\n";
        return;
    }
    adrPowerUp P = S.top;
    S.top = P->next;
    cout << "Power up " << P->nama << " selesai\n";
    delete P;
}

void showActivePowerUps(PowerUpStack S) {
    cout << "\n=== POWER UP AKTIF ===\n";
    if (isStackEmpty(S)) {
        cout << "Kosong\n";
        return;
    }
    adrPowerUp P = S.top;
    int i = 1;
    while (P != nullptr) {
        cout << i << ". " << P->nama
             << " | sisa " << P->durasi << " detik"
             << " | +" << P->bonus << "x";
        if (i == 1) cout << " (top)";
        cout << "\n";
        P = P->next;
        i++;
    }
}


void equipCharacterAndOutfit(RosterList &L, string idKarakter, string idOutfit) {
    adrKarakter target = findCharacter(L, idKarakter);
    if (target == nullptr) {
        cout << "Karakter tidak ada\n";
        return;
    }

    // reset semua karakter dan outfit dulu
    adrKarakter K = L.first;
    while (K != nullptr) {
        K->aktif = false;
        adrOutfit O = K->firstOutfit;
        while (O != nullptr) {
            O->dipakai = false;
            O = O->next;
        }
        K = K->next;
    }

    target->aktif = true;
    adrOutfit O = target->firstOutfit;
    bool ketemu = false;
    while (O != nullptr) {
        if (O->id == idOutfit) {
            O->dipakai = true;
            ketemu = true;
            break;
        }
        O = O->next;
    }

    cout << "Karakter aktif: " << target->nama << "\n";
    if (ketemu) {
        cout << "Pakai " << O->nama << " (+" << O->bonus << "x)\n";
    } else {
        cout << "Item tidak ada, main tanpa item\n";
    }
}

int countCharacterItems(RosterList L, string idKarakter) {
    adrKarakter K = findCharacter(L, idKarakter);
    if (K == nullptr) return -1;

    int jumlah = 0;
    adrOutfit O = K->firstOutfit;
    while (O != nullptr) {
        jumlah++;
        O = O->next;
    }
    return jumlah;
}

int calculateTotalMultiplier(RosterList L, PowerUpStack S) {
    int total = 1;

    adrKarakter K = L.first;
    while (K != nullptr) {
        if (K->aktif) {
            adrOutfit O = K->firstOutfit;
            while (O != nullptr) {
                if (O->dipakai) {
                    total += O->bonus;
                }
                O = O->next;
            }
        }
        K = K->next;
    }

    adrPowerUp P = S.top;
    while (P != nullptr) {
        total += P->bonus;
        P = P->next;
    }
    return total;
}

void simulateRun(RosterList L, PowerUpStack &S, int detik, int &skor) {
    int mult = calculateTotalMultiplier(L, S);
    int tambahan = detik * 100 * mult;
    skor += tambahan;

    cout << "\n--- LARI " << detik << " DETIK ---\n";
    cout << "Multiplier : " << mult << "x\n";
    cout << "Skor       : +" << tambahan << " (total " << skor << ")\n";


    if (!isStackEmpty(S)) {
        S.top->durasi -= detik;
        if (S.top->durasi <= 0) {
            cout << "Durasi power up habis\n";
            popPowerUp(S);
        } else {
            cout << "Sisa durasi " << S.top->nama << ": " << S.top->durasi << " detik\n";
        }
    }
}

void seedInitialData(RosterList &L, PowerUpStack &S) {
    insertCharacter(L, "C01", "Jake");
    insertCharacter(L, "C02", "Tricky");
    insertCharacter(L, "C03", "Fresh");
    insertCharacter(L, "C04", "Spike");
    insertCharacter(L, "C05", "Yutani");
    insertCharacter(L, "C06", "Lucy");
    insertCharacter(L, "C07", "Ninja");
    insertCharacter(L, "C08", "Tagbot");
    insertCharacter(L, "C09", "Tasha");
    insertCharacter(L, "C10", "Frank");

    insertOutfit(L, "C01", "O01", "Dark Outfit", "Outfit", 2);
    insertOutfit(L, "C01", "H01", "Starboard", "Hoverboard", 3);
    insertOutfit(L, "C02", "O02", "Heart Outfit", "Outfit", 3);
    insertOutfit(L, "C03", "O03", "Funk Outfit", "Outfit", 2);
    insertOutfit(L, "C04", "H02", "Bouncer", "Hoverboard", 4);
    insertOutfit(L, "C05", "O04", "Gadget Outfit", "Outfit", 5);
    insertOutfit(L, "C06", "O05", "Goth Outfit", "Outfit", 3);
    insertOutfit(L, "C07", "O06", "Flame Outfit", "Outfit", 4);
    insertOutfit(L, "C08", "H03", "Daredevil", "Hoverboard", 5);
    insertOutfit(L, "C10", "O07", "Clown Outfit", "Outfit", 4);

    equipCharacterAndOutfit(L, "C01", "H01");

    pushPowerUp(S, "Coin Magnet", 15, 2);
    pushPowerUp(S, "Jetpack", 12, 3);
    pushPowerUp(S, "Super Sneakers", 20, 2);
}
