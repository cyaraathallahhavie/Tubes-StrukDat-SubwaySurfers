#include "subway.h"
#include <iostream>

using namespace std;

int main() {
    RosterList roster;
    PowerUpStack activePowerUps;
    int totalSkor = 0;

    createRoster(roster);
    createStack(activePowerUps);

    seedInitialData(roster, activePowerUps);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n============================================\n";
        cout << "   SUBWAY SURFERS - MECHANIC SIMULATION\n";
        cout << "============================================\n";
        cout << "Total Skor : " << totalSkor << " | Multiplier Saat Ini: "
             << calculateTotalMultiplier(roster, activePowerUps) << "x\n";
        cout << "--------------------------------------------\n";
        cout << "[MLL - Roster Karakter & Outfit]\n";
        cout << "1. Lihat Semua Karakter & Outfit\n";
        cout << "2. Tambah Karakter Baru\n";
        cout << "3. Tambah Outfit / Hoverboard ke Karakter\n";
        cout << "4. Equip Karakter & Outfit/Hoverboard\n";
        cout << "5. Hapus Outfit / Hoverboard\n";
        cout << "6. Cek Jumlah Koleksi Item Karakter\n";
        cout << "--------------------------------------------\n";
        cout << "[Stack - Active Power-Up saat Lari]\n";
        cout << "7. Ambil Power-Up Baru (Push)\n";
        cout << "8. Lihat Tumpukan Power-Up Aktif\n";
        cout << "9. Simulasi Berlari (Hitung Skor & Kurangi Durasi)\n";
        cout << "10. Akhiri Power-Up Teratas Manual (Pop)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            showAllRoster(roster);
        } else if (pilihan == 2) {
            string id, nama;
            cout << "ID Karakter (misal C03): "; getline(cin >> ws, id);
            cout << "Nama Karakter: "; getline(cin >> ws, nama);
            insertCharacter(roster, id, nama);
        } else if (pilihan == 3) {
            string idChar, idOut, namaOut, kat;
            int bonus;
            cout << "ID Karakter Pemilik: "; getline(cin >> ws, idChar);
            cout << "ID Item (misal O03/H02): "; getline(cin >> ws, idOut);
            cout << "Nama Item: "; getline(cin >> ws, namaOut);
            cout << "Kategori (Outfit/Hoverboard): "; getline(cin >> ws, kat);
            cout << "Bonus Multiplier (angka): "; cin >> bonus;
            insertOutfit(roster, idChar, idOut, namaOut, kat, bonus);
        } else if (pilihan == 4) {
            string idChar, idOut;
            cout << "ID Karakter yang dipilih: "; getline(cin >> ws, idChar);
            cout << "ID Outfit/Hoverboard yang dipakai: "; getline(cin >> ws, idOut);
            equipCharacterAndOutfit(roster, idChar, idOut);
        } else if (pilihan == 5) {
            string idChar, idOut;
            cout << "ID Karakter Pemilik: "; getline(cin >> ws, idChar);
            cout << "ID Item yang dihapus: "; getline(cin >> ws, idOut);
            deleteOutfit(roster, idChar, idOut);
        } else if (pilihan == 6) {
            string idChar;
            cout << "ID Karakter yang dicek: "; getline(cin >> ws, idChar);
            int jumlah = countCharacterItems(roster, idChar);
            if (jumlah == -1) cout << "[!] Karakter tidak ditemukan.\n";
            else cout << "[i] Total koleksi item milik " << idChar << ": " << jumlah << " item.\n";
        } else if (pilihan == 7) {
            int jenis;
            cout << "Pilih Power-Up: 1. Jetpack (10s, +5x) | 2. Super Sneakers (15s, +3x) | 3. 2x Multiplier (20s, +4x): ";
            cin >> jenis;
            if (jenis == 1) pushPowerUp(activePowerUps, "Jetpack", 10, 5);
            else if (jenis == 2) pushPowerUp(activePowerUps, "Super Sneakers", 15, 3);
            else if (jenis == 3) pushPowerUp(activePowerUps, "2x Multiplier", 20, 4);
            else cout << "[!] Pilihan tidak valid.\n";
        } else if (pilihan == 8) {
            showActivePowerUps(activePowerUps);
        } else if (pilihan == 9) {
            int detik;
            cout << "Masukkan durasi lari (detik): "; cin >> detik;
            simulateRun(roster, activePowerUps, detik, totalSkor);
        } else if (pilihan == 10) {
            popPowerUp(activePowerUps);
        }
    }

    return 0;
}
