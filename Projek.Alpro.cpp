#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

// ================= STRUCT =================
struct Menu {
    string nama;
    int harga;
};

struct Pesanan {
    string namaMenu;
    int harga;
    int jumlah;
};

// ================= GLOBAL =================
Menu daftarMenu[100];
Pesanan daftarPesanan[100];

int jumlahMenu = 0;
int jumlahPesanan = 0;

// ================= VALIDASI INPUT =================
int inputAngka(string pesan) {
    int x;
    while (true) {
        cout << pesan;
        cin >> x;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus angka!\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
    }
}

// ================= FILE HANDLING =================
void simpanMenu() {
    ofstream file("menu.txt");
    for (int i = 0; i < jumlahMenu; i++) {
        file << daftarMenu[i].nama << endl;
        file << daftarMenu[i].harga << endl;
    }
    file.close();
}

void loadMenu() {
    ifstream file("menu.txt");
    jumlahMenu = 0;

    while (getline(file, daftarMenu[jumlahMenu].nama)) {
        file >> daftarMenu[jumlahMenu].harga;
        file.ignore();
        jumlahMenu++;
    }

    file.close();
}

// ================= MENU MANAGEMENT =================
void tambahMenu() {
    if (jumlahMenu >= 100) {
        cout << "Menu penuh!\n";
        return;
    }

    cout << "Nama menu : ";
    getline(cin, daftarMenu[jumlahMenu].nama);

    daftarMenu[jumlahMenu].harga = inputAngka("Harga     : ");

    jumlahMenu++;
    simpanMenu();

    cout << "Menu berhasil ditambahkan!\n";
}

void tampilMenu() {
    cout << "\n=== DAFTAR MENU ===\n";
    if (jumlahMenu == 0) {
        cout << "Belum ada menu.\n";
        return;
    }

    for (int i = 0; i < jumlahMenu; i++) {
        cout << i + 1 << ". " << daftarMenu[i].nama
             << " - Rp" << daftarMenu[i].harga << endl;
    }
}

// ================= HAPUS MENU =================
void hapusMenu() {
    tampilMenu();
    if (jumlahMenu == 0) return;

    int index = inputAngka("Pilih nomor menu yang dihapus: ");

    if (index < 1 || index > jumlahMenu) {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    for (int i = index - 1; i < jumlahMenu - 1; i++) {
        daftarMenu[i] = daftarMenu[i + 1];
    }

    jumlahMenu--;
    simpanMenu();

    cout << "Menu berhasil dihapus!\n";
}

// ================= SEARCH =================
void cariMenu() {
    string keyword;
    cout << "Cari nama menu: ";
    getline(cin, keyword);

    bool ditemukan = false;

    for (int i = 0; i < jumlahMenu; i++) {
        if (daftarMenu[i].nama == keyword) {
            cout << "Ditemukan: " << daftarMenu[i].nama
                 << " - Rp" << daftarMenu[i].harga << endl;
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Menu tidak ditemukan!\n";
    }
}

// ================= SORTING =================
void urutHarga() {
    for (int i = 0; i < jumlahMenu - 1; i++) {
        for (int j = 0; j < jumlahMenu - i - 1; j++) {
            if (daftarMenu[j].harga > daftarMenu[j + 1].harga) {
                swap(daftarMenu[j], daftarMenu[j + 1]);
            }
        }
    }
    cout << "Menu diurutkan berdasarkan harga.\n";
}

void urutNama() {
    for (int i = 0; i < jumlahMenu - 1; i++) {
        for (int j = 0; j < jumlahMenu - i - 1; j++) {
            if (daftarMenu[j].nama > daftarMenu[j + 1].nama) {
                swap(daftarMenu[j], daftarMenu[j + 1]);
            }
        }
    }
    cout << "Menu diurutkan berdasarkan nama.\n";
}

// ================= PESANAN =================
void tambahPesanan() {
    tampilMenu();
    if (jumlahMenu == 0) return;

    int pilihan = inputAngka("Pilih nomor menu: ");

    if (pilihan < 1 || pilihan > jumlahMenu) {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    int jumlah = inputAngka("Jumlah: ");

    daftarPesanan[jumlahPesanan].namaMenu = daftarMenu[pilihan - 1].nama;
    daftarPesanan[jumlahPesanan].harga = daftarMenu[pilihan - 1].harga;
    daftarPesanan[jumlahPesanan].jumlah = jumlah;

    jumlahPesanan++;

    cout << "Pesanan berhasil ditambahkan!\n";
}

// ================= STRUK =================
void tampilStruk() {
    int total = 0;

    cout << "\n=== STRUK ===\n";

    for (int i = 0; i < jumlahPesanan; i++) {
        int subtotal = daftarPesanan[i].harga * daftarPesanan[i].jumlah;

        cout << daftarPesanan[i].namaMenu
             << " x" << daftarPesanan[i].jumlah
             << " = Rp" << subtotal << endl;

        total += subtotal;
    }

    cout << "----------------\n";
    cout << "TOTAL: Rp" << total << endl;
}

// ================= MAIN =================
int main() {
    int pilihan;

    loadMenu();

    do {
        cout << "\n=== SISTEM RESTORAN ===\n";
        cout << "1. Tambah Menu\n";
        cout << "2. Lihat Menu\n";
        cout << "3. Hapus Menu\n";
        cout << "4. Cari Menu\n";
        cout << "5. Urut Harga\n";
        cout << "6. Urut Nama\n";
        cout << "7. Tambah Pesanan\n";
        cout << "8. Lihat Struk\n";
        cout << "9. Keluar\n";

        pilihan = inputAngka("Pilih: ");

        switch (pilihan) {
            case 1: tambahMenu(); break;
            case 2: tampilMenu(); break;
            case 3: hapusMenu(); break;
            case 4: cariMenu(); break;
            case 5: urutHarga(); break;
            case 6: urutNama(); break;
            case 7: tambahPesanan(); break;
            case 8: tampilStruk(); break;
        }

    } while (pilihan != 9);

    return 0;
}
