# Subway Surfers - Mechanic Simulation (Tugas Besar Struktur Data)

Simulasi mekanik permainan **Subway Surfers** berbasis terminal (CLI) dalam bahasa **C++** yang mengimplementasikan struktur data **Multi Linked List (MLL)** dan **Stack (LIFO)**.

Program ini memodelkan pengelolaan koleksi karakter beserta *Outfit* dan *Hoverboard* milik masing-masing karakter menggunakan **Multi Linked List (1-to-N)**, serta mekanik tumpukan *Power-Up* aktif selama sesi berlari menggunakan **Stack berbasis Singly Linked List**.

---

## Daftar Isi

- [Struktur Data yang Digunakan](#struktur-data-yang-digunakan)
- [Arsitektur Program & File](#arsitektur-program--file)
- [Fitur Aplikasi & Data Awal](#fitur-aplikasi--data-awal)
- [Mekanisme Perhitungan Skor & Multiplier](#mekanisme-perhitungan-skor--multiplier)
- [Cara Kompilasi dan Menjalankan](#cara-kompilasi-dan-menjalankan)
- [Contoh Tampilan Menu](#contoh-tampilan-menu)
- [Anggota Kelompok](#anggota-kelompok)

---

## Struktur Data yang Digunakan

### 1. Multi Linked List (1-to-N / Parent–Child)

Digunakan pada `RosterList` untuk menyimpan daftar karakter (*parent*) di mana setiap karakter memiliki *singly linked list* item (`Outfit` / `Hoverboard`) (*child*).

- **Wrapper (`RosterList`)**: menyimpan pointer `first` (`adrKarakter`) menuju simpul karakter pertama.
- **Parent (`elmKarakter`, pointer `adrKarakter`)**: `id` (`string`), `nama` (`string`), `aktif` (`bool`), `firstOutfit` (`adrOutfit`), `next` (`adrKarakter`).
- **Child (`elmOutfit`, pointer `adrOutfit`)**: `id` (`string`), `nama` (`string`), `kategori` (`string`), `bonus` (`int`), `dipakai` (`bool`), `next` (`adrOutfit`).

```text
RosterList.first
   │
   ▼
[C01 | Jake | aktif] ──next──► [C02 | Tricky] ──next──► ... ──► [C10 | Frank] ──► nullptr
   │                              │
   │ firstOutfit                  │ firstOutfit
   ▼                              ▼
[O01 | Dark Outfit | +2x]      [O02 | Heart Outfit | +3x] ──► nullptr
   │
   │ next
   ▼
[H01 | Starboard | +3x | dipakai] ──► nullptr
```

### 2. Stack (LIFO — Singly Linked List)

Digunakan pada `PowerUpStack` untuk menumpuk *Power-Up* aktif saat berlari. Efek *Power-Up* yang paling terakhir diambil berada di posisi teratas (`top`) dan durasinya berkurang serta berakhir lebih dahulu saat simulasi lari dijalankan.

- **Wrapper (`PowerUpStack`)**: menyimpan pointer `top` (`adrPowerUp`).
- **Node (`elmPowerUp`, pointer `adrPowerUp`)**: `nama` (`string`), `durasi` (`int`), `bonus` (`int`), `next` (`adrPowerUp`).

```text
PowerUpStack.top
   │
   ▼
[Super Sneakers | 20s | +2x]  <-- TOP (durasi berkurang / di-pop duluan)
   │
   ▼
[Jetpack | 12s | +3x]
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
| `subway.h` | Deklarasi tipe data abstrak (`struct`, pointer `adrKarakter`/`adrOutfit`/`adrPowerUp`) dan prototipe seluruh fungsi/prosedur. |
| `subway.cpp` | Implementasi operasi MLL, operasi Stack, perhitungan multiplier, simulasi lari (`simulateRun`), dan data awal (`seedInitialData`). |
| `main.cpp` | Antarmuka menu interaktif berbasis konsol (CLI) untuk menjalankan seluruh fitur simulasi. |
| `subway.cbp` | File proyek Code::Blocks IDE untuk kompilasi dan eksekusi langsung. |
| `input.txt` | Berkas skenario input uji otomatis (mencakup seluruh menu `1`–`10` dan keluar `0`). |
| `.gitignore` | Mengabaikan direktori build (`bin/`, `obj/`) dan berkas lokal IDE (`*.depend`, `*.layout`, `*.exe`). |

### Ringkasan Fungsi & Prosedur (`subway.h`)

| Kelompok | Fungsi / Prosedur | Keterangan |
| :--- | :--- | :--- |
| **Primitif MLL** | `createRoster`, `allocateCharacter`, `allocateOutfit` | Inisialisasi list kosong (`L.first = nullptr`) dan alokasi simpul dinamis karakter/item. |
| | `findCharacter` | Mencari alamat simpul karakter berdasarkan `idKarakter`. |
| | `insertCharacter` | Menambahkan karakter baru di akhir list setelah memvalidasi keunikan `id`. |
| | `insertOutfit` | Menambahkan item baru pada karakter target setelah memastikan `idOutfit` unik secara global di seluruh roster. |
| | `deleteOutfit` | Menghapus simpul item tertentu milik karakter target dan mendealokasikan memorinya (`delete P`). |
| | `showAllRoster` | Menampilkan seluruh daftar karakter beserta koleksi item dan status aktif/dipakai. |
| **Primitif Stack** | `createStack`, `isStackEmpty`, `allocatePowerUp` | Inisialisasi stack kosong (`S.top = nullptr`), cek kekosongan, dan alokasi simpul power-up. |
| | `pushPowerUp`, `popPowerUp` | Menambah power-up ke puncak stack dan melepas elemen teratas beserta dealokasi memori (`O(1)`). |
| | `showActivePowerUps` | Menampilkan isi tumpukan power-up aktif dari `TOP` ke bawah. |
| **Mekanik Game** | `equipCharacterAndOutfit` | Mereset status aktif/dipakai seluruh roster, lalu mengaktifkan 1 karakter dan 1 item pilihan. |
| | `countCharacterItems` | Menghitung jumlah koleksi item pada karakter tertentu (`-1` jika karakter tidak ditemukan). |
| | `calculateTotalMultiplier` | Menghitung total multiplier dari basis (`1x`), item aktif pada MLL, dan seluruh power-up di Stack. |
| | `simulateRun` | Menjalankan simulasi lari selama `detik` detik, menambah `skor`, mengurangi `S.top->durasi`, dan otomatis `pop` jika habis (`<= 0`). |
| | `seedInitialData` | Mengisi 10 karakter awal, 10 item awal, equip `C01`–`H01`, serta 3 power-up awal. |

---

## Fitur Aplikasi & Data Awal

Saat program pertama kali dijalankan, `seedInitialData` otomatis memuat:
- **10 Karakter (`C01`–`C10`)** dan **10 Item**:
  - `C01` **Jake** *(aktif)*: `O01` *Dark Outfit* (`Outfit`, `+2x`), `H01` *Starboard* (`Hoverboard`, `+3x`, **dipakai**)
  - `C02` **Tricky**: `O02` *Heart Outfit* (`Outfit`, `+3x`)
  - `C03` **Fresh**: `O03` *Funk Outfit* (`Outfit`, `+2x`)
  - `C04` **Spike**: `H02` *Bouncer* (`Hoverboard`, `+4x`)
  - `C05` **Yutani**: `O04` *Gadget Outfit* (`Outfit`, `+5x`)
  - `C06` **Lucy**: `O05` *Goth Outfit* (`Outfit`, `+3x`)
  - `C07` **Ninja**: `O06` *Flame Outfit* (`Outfit`, `+4x`)
  - `C08` **Tagbot**: `H03` *Daredevil* (`Hoverboard`, `+5x`)
  - `C09` **Tasha**: *(sengaja dibiarkan kosong untuk pengujian child list kosong)*
  - `C10` **Frank**: `O07` *Clown Outfit* (`Outfit`, `+4x`)
- **3 Power-Up awal** pada `PowerUpStack` (dari bawah ke atas):
  1. `Coin Magnet` (`15 detik`, `+2x`)
  2. `Jetpack` (`12 detik`, `+3x`)
  3. `Super Sneakers` (`20 detik`, `+2x`) — posisi **TOP**

Menu interaktif yang tersedia:

1. **Lihat karakter** — Menampilkan seluruh karakter dan koleksi outfit/hoverboard.
2. **Tambah karakter** — Menambahkan karakter baru (menolak ID duplikat).
3. **Tambah outfit/hoverboard** — Menambahkan item ke karakter tertentu (menolak ID item duplikat secara global).
4. **Pilih karakter & outfit** — Mengganti karakter aktif dan item yang dipakai.
5. **Hapus outfit/hoverboard** — Menghapus item tertentu dari daftar milik karakter.
6. **Jumlah item karakter** — Menampilkan total koleksi item milik satu karakter.
7. **Ambil power up** — Memilih 1 dari 3 preset power-up: *Jetpack* (`10 detik, +5x`), *Super Sneakers* (`15 detik, +3x`), atau *2x Multiplier* (`20 detik, +4x`).
8. **Lihat power up aktif** — Menampilkan tumpukan power-up aktif dari `TOP` ke bawah.
9. **Lari** — Memasukkan durasi lari (detik), menambahkan skor, dan mengurangi durasi power-up teratas (otomatis `pop` jika `<= 0`).
10. **Hapus power up teratas** — Mengakhiri power-up di posisi `TOP` secara manual.
0. **Keluar** — Menghentikan program.

---

## Mekanisme Perhitungan Skor & Multiplier

1. **Total Multiplier** (`calculateTotalMultiplier`):
   - `Total Multiplier = 1 + Bonus Item Dipakai + Total Bonus Seluruh Power-Up di Stack`
   - *(Pada kondisi awal: `1` basis + `3` Starboard + `2` Coin Magnet + `3` Jetpack + `2` Super Sneakers = **11x**)*
2. **Skor Lari** (`simulateRun`):
   - `Tambahan Skor = detik × 100 × Total Multiplier`
3. Setiap kali simulasi lari dijalankan, `S.top->durasi` dikurangi sebesar `detik`. Jika `S.top->durasi <= 0`, elemen teratas otomatis dikeluarkan melalui `popPowerUp(S)`.

---

## Cara Kompilasi dan Menjalankan

### Prasyarat
- Compiler C++ yang mendukung minimal standar **C++11** (`g++` / MinGW-w64, Clang), atau **Code::Blocks IDE** dengan membuka `subway.cbp`.

### Kompilasi via Terminal (`g++`)

```bash
g++ -std=c++11 main.cpp subway.cpp -o subway_sim
```

### Menjalankan Program

**Mode Interaktif:**
- Windows (PowerShell / CMD):
  ```powershell
  .\subway_sim.exe
  ```
- Linux / macOS:
  ```bash
  ./subway_sim
  ```

**Mode Pengujian Otomatis dengan `input.txt`:**
- Windows (PowerShell):
  ```powershell
  Get-Content input.txt | .\subway_sim.exe
  ```
- Windows (CMD) / Linux / macOS:
  ```bash
  ./subway_sim < input.txt
  ```

> **Catatan Input:** Pada Menu 2 dan Menu 3, input `nama` dibaca dengan `cin >>`, sehingga gunakan satu kata tanpa spasi (atau gunakan *underscore*, misalnya `Dark_Outfit`).

---

## Contoh Tampilan Menu

```text
===== SUBWAY SURFERS =====
Skor: 0 | Multiplier: 11x

-- Karakter & Outfit --
1. Lihat karakter
2. Tambah karakter
3. Tambah outfit/hoverboard
4. Pilih karakter & outfit
5. Hapus outfit/hoverboard
6. Jumlah item karakter

-- Power Up --
7. Ambil power up
8. Lihat power up aktif
9. Lari
10. Hapus power up teratas
0. Keluar
Pilih:
```

---

## Anggota Kelompok

- **Cyara Athalah Havie** — `103052500015`
- **Jauza Naila Zaahira** — `103052500072`
- **Guidomelvin** — `103052530008`

**BS1DS-49-REG-03**  
Tugas Besar Struktur Data 2026/2027 — S1 Sains Data, Fakultas Informatika, Telkom University
