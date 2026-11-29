# Subway Surfers - Mechanic Simulation

Simulasi mekanik permainan **Subway Surfers** berbasis terminal (CLI) dalam bahasa **C++** yang mengimplementasikan struktur data **Multi Linked List (MLL)** dan **Stack (LIFO)**.

Program ini memodelkan manajemen roster karakter beserta koleksi item (*Outfit* dan *Hoverboard*) milik masing-masing karakter menggunakan **Multi Linked List (1-to-N)**, serta mekanik tumpukan *Power-Up* aktif selama simulasi berlari menggunakan **Stack berbasis Linked List**.

---

## Daftar Isi

- [Struktur Data yang Digunakan](#struktur-data-yang-digunakan)
- [Arsitektur Program & File](#arsitektur-program--file)
- [Fitur Aplikasi](#fitur-aplikasi)
- [Mekanisme Perhitungan Skor & Multiplier](#mekanisme-perhitungan-skor--multiplier)
- [Cara Kompilasi dan Menjalankan](#cara-kompilasi-dan-menjalankan)
- [Contoh Tampilan Menu](#contoh-tampilan-menu)
- [Kontributor](#kontributor)

---

## Struktur Data yang Digunakan

### 1. Multi Linked List (1-to-N / Parent–Child)

Digunakan pada `RosterList` untuk menyimpan daftar karakter (*parent*) di mana setiap karakter memiliki singly linked list item (`Outfit` / `Hoverboard`) (*child*).

- **Parent (`CharacterNode`)**: `idChar`, `namaChar`, `isActive`, `firstOutfit`, `next`
- **Child (`OutfitNode`)**: `idOutfit`, `namaOutfit`, `kategori`, `bonusMultiplier`, `isEquipped`, `next`

```text
RosterList.first
   │
   ▼
[C01 | Jake | ACTIVE] ──next──► [C02 | Tricky] ──next──► nullptr
   │                                │
   │ firstOutfit                    │ firstOutfit
   ▼                                ▼
[O01 | Dark Outfit | +2x]       [O02 | Heart Outfit | +3x] ──next──► nullptr
   │
   │ next
   ▼
[H01 | Starboard | +3x | EQUIPPED] ──next──► nullptr
```

### 2. Stack (LIFO — Linked List)

Digunakan pada `PowerUpStack` untuk menumpuk *Power-Up* yang diambil saat berlari. Efek *Power-Up* yang paling baru diambil berada di posisi paling atas (`top`) dan durasinya akan berkurang lebih dulu saat simulasi berlari dijalankan.

- **Node (`PowerUpNode`)**: `namaPowerUp`, `sisaDurasi`, `bonusMultiplier`, `next`

```text
PowerUpStack.top
   │
   ▼
[Jetpack | 10s | +5x]       <-- TOP (durasi habis/di-pop duluan)
   │
   ▼
[Coin Magnet | 15s | +2x]
   │
   ▼
nullptr
```

---

## Arsitektur Program & File

| File | Deskripsi |
| :--- | :--- |
| `subway.h` | Deklarasi tipe data (`struct` dan pointer) serta prototipe seluruh fungsi/prosedur MLL, Stack, dan simulasi. |
| `subway.cpp` | Implementasi operasi MLL, operasi Stack, perhitungan multiplier, simulasi lari (`simulateRun`), dan data awal (`seedInitialData`). |
| `main.cpp` | Antarmuka menu interaktif berbasis konsol (CLI) untuk menjalankan seluruh fitur simulasi. |
| `.gitignore` | Mengabaikan direktori hasil build `bin/` dan `obj/`. |

### Ringkasan Fungsi (`subway.h`)

| Kelompok | Fungsi / Prosedur | Keterangan |
| :--- | :--- | :--- |
| **MLL (Roster & Item)** | `createRoster`, `allocateCharacter`, `allocateOutfit` | Inisialisasi list kosong dan alokasi node karakter/item. |
| | `findCharacter` | Mencari node karakter berdasarkan `idChar`. |
| | `insertCharacter`, `insertOutfit` | Menambahkan karakter baru (unik berdasarkan ID) dan item ke child list karakter. |
| | `deleteOutfit` | Menghapus item (`Outfit`/`Hoverboard`) tertentu milik sebuah karakter. |
| | `showAllRoster` | Menampilkan seluruh karakter beserta daftar item dan status aktif/terpasang. |
| | `countCharacterItems` | Menghitung jumlah koleksi item pada karakter tertentu. |
| **Stack (Power-Up)** | `createStack`, `isStackEmpty`, `allocatePowerUp` | Inisialisasi stack kosong, cek kekosongan, dan alokasi node power-up. |
| | `pushPowerUp`, `popPowerUp` | Menambah power-up baru ke puncak stack dan melepas/menghapus elemen teratas. |
| | `showActivePowerUps` | Menampilkan isi tumpukan power-up aktif dari `TOP` ke `BOTTOM`. |
| **Mekanik Game** | `equipCharacterAndOutfit` | Mengganti karakter aktif sekaligus memasang item tertentu (hanya 1 karakter aktif & 1 item terpasang). |
| | `calculateTotalMultiplier` | Menghitung total multiplier aktif dari base (`1x`), item terpasang, dan seluruh power-up di stack. |
| | `simulateRun` | Menjalankan simulasi lari selama `detikLari` detik, menambah skor, dan mengurangi durasi power-up teratas. |
| | `seedInitialData` | Mengisi data awal otomatis saat program dijalankan. |

---

## Fitur Aplikasi

Saat pertama kali dijalankan, `seedInitialData` otomatis memuat data awal:
- Karakter `C01` (**Jake**) dengan item `O01` (*Dark Outfit*, `+2x`) dan `H01` (*Starboard*, `+3x`, langsung `[EQUIPPED]`).
- Karakter `C02` (**Tricky**) dengan item `O02` (*Heart Outfit*, `+3x`).
- Power-Up awal di stack: **Coin Magnet** (durasi `15s`, bonus `+2x`).

Menu interaktif yang tersedia:

1. **Lihat Semua Karakter & Outfit** — Menampilkan hierarki MLL seluruh karakter dan item.
2. **Tambah Karakter Baru** — Menambahkan karakter baru dengan ID dan nama.
3. **Tambah Outfit / Hoverboard ke Karakter** — Menambahkan item ke karakter tertentu dengan kategori dan bonus multiplier.
4. **Equip Karakter & Outfit/Hoverboard** — Mengubah karakter aktif dan item yang digunakan.
5. **Hapus Outfit / Hoverboard** — Menghapus item tertentu dari daftar milik karakter.
6. **Cek Jumlah Koleksi Item Karakter** — Menghitung jumlah item yang dimiliki suatu karakter.
7. **Ambil Power-Up Baru (Push)** — Memilih satu dari 3 power-up (*Jetpack* `10s/+5x`, *Super Sneakers* `15s/+3x`, *2x Multiplier* `20s/+4x`).
8. **Lihat Tumpukan Power-Up Aktif** — Menampilkan urutan stack power-up dari `TOP` ke `BOTTOM`.
9. **Simulasi Berlari** — Memasukkan durasi lari (detik), menambahkan skor, dan mengurangi durasi power-up teratas (otomatis `pop` jika durasi `<= 0`).
10. **Akhiri Power-Up Teratas Manual (Pop)** — Menghentikan paksa power-up di posisi `TOP`.
0. **Keluar** — Menghentikan program.

---

## Mekanisme Perhitungan Skor & Multiplier

1. **Total Multiplier** dihitung melalui `calculateTotalMultiplier`:
   - `Total Multiplier = 1 + Bonus Item Terpasang + Total Bonus Power-Up Aktif di Stack`
   - *(Pada kondisi awal: `1` base + `3` dari Starboard + `2` dari Coin Magnet = **6x**)*
2. **Skor Lari** pada `simulateRun`:
   - `Skor Didapat = detikLari × 100 × Total Multiplier`
3. Setiap kali simulasi lari dijalankan, `sisaDurasi` pada power-up teratas (`top`) berkurang sebesar `detikLari`. Jika `sisaDurasi <= 0`, node teratas otomatis dikeluarkan (`popPowerUp`).

---

## Cara Kompilasi dan Menjalankan

### Prasyarat
- Compiler C++ yang mendukung standar minimal **C++11** (misalnya `g++` / MinGW-w64, Clang, atau IDE seperti Code::Blocks / VS Code).

### Kompilasi dengan `g++`

```bash
g++ -std=c++11 main.cpp subway.cpp -o subway_sim
```

Atau simpan hasil kompilasi ke folder `bin/` (folder `bin/` sudah diabaikan di `.gitignore`):

```bash
mkdir bin
g++ -std=c++11 main.cpp subway.cpp -o bin/subway_sim
```

### Menjalankan Program

**Windows (PowerShell / CMD):**
```powershell
.\subway_sim.exe
```

**Linux / macOS:**
```bash
./subway_sim
```

---

## Contoh Tampilan Menu

```text
============================================
   SUBWAY SURFERS - MECHANIC SIMULATION
============================================
Total Skor : 0 | Multiplier Saat Ini: 6x
--------------------------------------------
[MLL - Roster Karakter & Outfit]
1. Lihat Semua Karakter & Outfit
2. Tambah Karakter Baru
3. Tambah Outfit / Hoverboard ke Karakter
4. Equip Karakter & Outfit/Hoverboard
5. Hapus Outfit / Hoverboard
6. Cek Jumlah Koleksi Item Karakter
--------------------------------------------
[Stack - Active Power-Up saat Lari]
7. Ambil Power-Up Baru (Push)
8. Lihat Tumpukan Power-Up Aktif
9. Simulasi Berlari (Hitung Skor & Kurangi Durasi)
10. Akhiri Power-Up Teratas Manual (Pop)
0. Keluar
Pilihan:
```

---

## Kontributor

- Cyara Athalah Havie
- Jauza Naila Zaahira
- Guidomelvin 

BS1DS-49-REG-03\
Tugas Besar Struktur Data 2026/2027

