#include "subway.h"
#include <iostream>

using namespace std;

int main() {
    RosterList L;
    PowerUpStack S;
    int skor = 0;

    createRoster(L);
    createStack(S);
    seedInitialData(L, S);

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n===== SUBWAY SURFERS =====\n";
        cout << "Skor: " << skor << " | Multiplier: "
             << calculateTotalMultiplier(L, S) << "x\n";
        cout << "\n-- Karakter & Outfit --\n";
        cout << "1. Lihat karakter\n";
        cout << "2. Tambah karakter\n";
        cout << "3. Tambah outfit/hoverboard\n";
        cout << "4. Pilih karakter & outfit\n";
        cout << "5. Hapus outfit/hoverboard\n";
        cout << "6. Jumlah item karakter\n";
        cout << "\n-- Power Up --\n";
        cout << "7. Ambil power up\n";
        cout << "8. Lihat power up aktif\n";
        cout << "9. Lari\n";
        cout << "10. Hapus power up teratas\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            showAllRoster(L);
        } else if (pilih == 2) {
            string id, nama;
            cout << "ID karakter: ";
            cin >> id;
            cout << "Nama: ";
            cin >> nama;
            insertCharacter(L, id, nama);
        } else if (pilih == 3) {
            string idKarakter, idOutfit, nama, kategori;
            int bonus;
            cout << "ID karakter: ";
            cin >> idKarakter;
            cout << "ID item: ";
            cin >> idOutfit;
            cout << "Nama item: ";
            cin >> nama;
            cout << "Kategori (Outfit/Hoverboard): ";
            cin >> kategori;
            cout << "Bonus: ";
            cin >> bonus;
            insertOutfit(L, idKarakter, idOutfit, nama, kategori, bonus);
        } else if (pilih == 4) {
            string idKarakter, idOutfit;
            cout << "ID karakter: ";
            cin >> idKarakter;
            cout << "ID item: ";
            cin >> idOutfit;
            equipCharacterAndOutfit(L, idKarakter, idOutfit);
        } else if (pilih == 5) {
            string idKarakter, idOutfit;
            cout << "ID karakter: ";
            cin >> idKarakter;
            cout << "ID item: ";
            cin >> idOutfit;
            deleteOutfit(L, idKarakter, idOutfit);
        } else if (pilih == 6) {
            string idKarakter;
            cout << "ID karakter: ";
            cin >> idKarakter;
            int jumlah = countCharacterItems(L, idKarakter);
            if (jumlah == -1) {
                cout << "Karakter tidak ada\n";
            } else {
                cout << idKarakter << " punya " << jumlah << " item\n";
            }
        } else if (pilih == 7) {
            int jenis;
            cout << "1. Jetpack (10 detik, +5x)\n";
            cout << "2. Super Sneakers (15 detik, +3x)\n";
            cout << "3. 2x Multiplier (20 detik, +4x)\n";
            cout << "Pilih: ";
            cin >> jenis;
            if (jenis == 1) pushPowerUp(S, "Jetpack", 10, 5);
            else if (jenis == 2) pushPowerUp(S, "Super Sneakers", 15, 3);
            else if (jenis == 3) pushPowerUp(S, "2x Multiplier", 20, 4);
            else cout << "Pilihan salah\n";
        } else if (pilih == 8) {
            showActivePowerUps(S);
        } else if (pilih == 9) {
            int detik;
            cout << "Lama lari (detik): ";
            cin >> detik;
            simulateRun(L, S, detik, skor);
        } else if (pilih == 10) {
            popPowerUp(S);
        }
    }

    return 0;
}
