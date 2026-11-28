#include "subway.h"

void createRoster(RosterList &L) {
    L.first = nullptr;
}

addressChar allocateCharacter(string id, string nama) {
    addressChar newNode = new CharacterNode;
    newNode->idChar = id;
    newNode->namaChar = nama;
    newNode->isActive = false;
    newNode->firstOutfit = nullptr;
    newNode->next = nullptr;
    return newNode;
}

addressOutfit allocateOutfit(string id, string nama, string kategori, int bonus) {
    addressOutfit newNode = new OutfitNode;
    newNode->idOutfit = id;
    newNode->namaOutfit = nama;
    newNode->kategori = kategori;
    newNode->bonusMultiplier = bonus;
    newNode->isEquipped = false;
    newNode->next = nullptr;
    return newNode;
}

addressChar findCharacter(RosterList L, string idChar) {
    addressChar curr = L.first;
    while (curr != nullptr) {
        if (curr->idChar == idChar) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void insertCharacter(RosterList &L, string id, string nama) {
    if (findCharacter(L, id) != nullptr) {
        cout << "[!] ID Karakter sudah terdaftar.\n";
        return;
    }
    addressChar newNode = allocateCharacter(id, nama);
    if (L.first == nullptr) {
        L.first = newNode;
    } else {
        addressChar curr = L.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    cout << "[+] Karakter '" << nama << "' berhasil ditambahkan.\n";
}

void insertOutfit(RosterList &L, string idChar, string idOut, string namaOut, string kategori, int bonus) {
    addressChar parent = findCharacter(L, idChar);
    if (parent == nullptr) {
        cout << "[!] Karakter dengan ID " << idChar << " tidak ditemukan.\n";
        return;
    }

    addressOutfit newOutfit = allocateOutfit(idOut, namaOut, kategori, bonus);
    if (parent->firstOutfit == nullptr) {
        parent->firstOutfit = newOutfit;
    } else {
        addressOutfit curr = parent->firstOutfit;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newOutfit;
    }
    cout << "[+] " << kategori << " '" << namaOut << "' ditambahkan ke " << parent->namaChar << ".\n";
}

void deleteOutfit(RosterList &L, string idChar, string idOut) {
    addressChar parent = findCharacter(L, idChar);
    if (parent == nullptr || parent->firstOutfit == nullptr) {
        cout << "[!] Data tidak ditemukan.\n";
        return;
    }

    addressOutfit curr = parent->firstOutfit;
    addressOutfit prev = nullptr;

    while (curr != nullptr && curr->idOutfit != idOut) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[!] ID Outfit/Hoverboard tidak ditemukan pada karakter ini.\n";
        return;
    }

    if (prev == nullptr) {
        parent->firstOutfit = curr->next;
    } else {
        prev->next = curr->next;
    }
    cout << "[-] Item '" << curr->namaOutfit << "' berhasil dihapus.\n";
    delete curr;
}

void showAllRoster(RosterList L) {
    if (L.first == nullptr) {
        cout << "Belum ada karakter yang dimiliki.\n";
        return;
    }
    cout << "\n=== KOLEKSI KARAKTER & OUTFIT (MULTI LINKED LIST) ===\n";
    addressChar currChar = L.first;
    while (currChar != nullptr) {
        cout << "[" << currChar->idChar << "] " << currChar->namaChar
             << (currChar->isActive ? " (ACTIVE)" : "") << "\n";

        addressOutfit currOut = currChar->firstOutfit;
        if (currOut == nullptr) {
            cout << "    -> Belum memiliki Outfit/Hoverboard\n";
        }
        while (currOut != nullptr) {
            cout << "    -> [" << currOut->idOutfit << "] " << currOut->namaOutfit
                 << " (" << currOut->kategori << " | +" << currOut->bonusMultiplier << "x)"
                 << (currOut->isEquipped ? " [EQUIPPED]" : "") << "\n";
            currOut = currOut->next;
        }
        currChar = currChar->next;
    }
}

void createStack(PowerUpStack &S) {
    S.top = nullptr;
}

bool isStackEmpty(PowerUpStack S) {
    return S.top == nullptr;
}

addressPowerUp allocatePowerUp(string nama, int durasi, int bonus) {
    addressPowerUp newNode = new PowerUpNode;
    newNode->namaPowerUp = nama;
    newNode->sisaDurasi = durasi;
    newNode->bonusMultiplier = bonus;
    newNode->next = nullptr;
    return newNode;
}

void pushPowerUp(PowerUpStack &S, string nama, int durasi, int bonus) {
    addressPowerUp newNode = allocatePowerUp(nama, durasi, bonus);
    newNode->next = S.top;
    S.top = newNode;
    cout << "[PUSH] Power-Up '" << nama << "' aktif di tumpukan teratas (Durasi: " << durasi << "s).\n";
}

void popPowerUp(PowerUpStack &S) {
    if (isStackEmpty(S)) {
        cout << "[!] Tidak ada Power-Up yang sedang aktif.\n";
        return;
    }
    addressPowerUp temp = S.top;
    S.top = S.top->next;
    cout << "[POP] Efek Power-Up '" << temp->namaPowerUp << "' telah berakhir/dilepas.\n";
    delete temp;
}

void showActivePowerUps(PowerUpStack S) {
    cout << "\n=== TUMPUKAN POWER-UP AKTIF (STACK: TOP -> BOTTOM) ===\n";
    if (isStackEmpty(S)) {
        cout << "(Kosong - Tidak ada efek Power-Up aktif)\n";
        return;
    }
    addressPowerUp curr = S.top;
    int pos = 1;
    while (curr != nullptr) {
        cout << pos << ". " << curr->namaPowerUp
             << " | Sisa Durasi: " << curr->sisaDurasi << "s"
             << " | Bonus: +" << curr->bonusMultiplier << "x"
             << (pos == 1 ? " <-- [TOP / HABIS DULUAN]" : "") << "\n";
        curr = curr->next;
        pos++;
    }
}

void equipCharacterAndOutfit(RosterList &L, string idChar, string idOut) {
    addressChar targetChar = findCharacter(L, idChar);
    if (targetChar == nullptr) {
        cout << "[!] Karakter tidak ditemukan.\n";
        return;
    }

    addressChar c = L.first;
    while (c != nullptr) {
        c->isActive = false;
        addressOutfit o = c->firstOutfit;
        while (o != nullptr) {
            o->isEquipped = false;
            o = o->next;
        }
        c = c->next;
    }

    targetChar->isActive = true;
    addressOutfit currOut = targetChar->firstOutfit;
    bool foundOut = false;
    while (currOut != nullptr) {
        if (currOut->idOutfit == idOut) {
            currOut->isEquipped = true;
            foundOut = true;
            break;
        }
        currOut = currOut->next;
    }

    cout << "Karakter aktif diubah ke: " << targetChar->namaChar << "\n";
    if (foundOut) {
        cout << "Item terpasang: " << currOut->namaOutfit << " (+" << currOut->bonusMultiplier << "x Multiplier)\n";
    } else {
        cout << "ID Item tidak ditemukan, karakter berjalan tanpa item tambahan.\n";
    }
}

int countCharacterItems(RosterList L, string idChar) {
    addressChar target = findCharacter(L, idChar);
    if (target == nullptr) return -1;

    int count = 0;
    addressOutfit curr = target->firstOutfit;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

int calculateTotalMultiplier(RosterList L, PowerUpStack S) {
    int totalMult = 1;

    addressChar c = L.first;
    while (c != nullptr) {
        if (c->isActive) {
            addressOutfit o = c->firstOutfit;
            while (o != nullptr) {
                if (o->isEquipped) {
                    totalMult += o->bonusMultiplier;
                }
                o = o->next;
            }
        }
        c = c->next;
    }

    addressPowerUp p = S.top;
    while (p != nullptr) {
        totalMult += p->bonusMultiplier;
        p = p->next;
    }
    return totalMult;
}

void simulateRun(RosterList L, PowerUpStack &S, int detikLari, int &totalSkor) {
    int mult = calculateTotalMultiplier(L, S);
    int skorDidapat = detikLari * 100 * mult;
    totalSkor += skorDidapat;

    cout << "\n--- SIMULASI LARI (" << detikLari << " DETIK) ---\n";
    cout << "Multiplier Aktif : " << mult << "x\n";
    cout << "Skor Didapat     : +" << skorDidapat << " (Total Skor: " << totalSkor << ")\n";

    if (!isStackEmpty(S)) {
        S.top->sisaDurasi -= detikLari;
        if (S.top->sisaDurasi <= 0) {
            cout << "Waktu habis untuk Power-Up teratas!\n";
            popPowerUp(S);
        } else {
            cout << "Sisa durasi '" << S.top->namaPowerUp << "': " << S.top->sisaDurasi << "s\n";
        }
    }
}

void seedInitialData(RosterList &L, PowerUpStack &S) {
    insertCharacter(L, "C01", "Jake");
    insertCharacter(L, "C02", "Tricky");
    insertOutfit(L, "C01", "O01", "Dark Outfit", "Outfit", 2);
    insertOutfit(L, "C01", "H01", "Starboard", "Hoverboard", 3);
    insertOutfit(L, "C02", "O02", "Heart Outfit", "Outfit", 3);
    equipCharacterAndOutfit(L, "C01", "H01");
    pushPowerUp(S, "Coin Magnet", 15, 2);
}
