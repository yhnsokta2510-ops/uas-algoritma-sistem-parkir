#include <iostream>
#include <string>
using namespace std;

// Struktur data kendaraan
struct Kendaraan {
    string nomorPolisi;
    string jenisKendaraan;
    int durasi;
    int totalBiaya;
};

// Fungsi menghitung tarif parkir
int hitungTarif(int jenis, int durasi) {
    int tarifAwal, tarifLanjutan;

    if (jenis == 1) {
        tarifAwal = 2000;
        tarifLanjutan = 1000;
    } else {
        tarifAwal = 5000;
        tarifLanjutan = 2000;
    }

    if (durasi == 1) {
        return tarifAwal;
    } else {
        return tarifAwal + (durasi - 1) * tarifLanjutan;
    }
}

// Fungsi input kendaraan
void inputKendaraan(Kendaraan *k) {
    int pilihan;

    cout << "\n===== INPUT DATA KENDARAAN =====" << endl;

    cout << "Masukkan Nomor Polisi: ";
    getline(cin, k->nomorPolisi);

    while (k->nomorPolisi.empty()) {
        cout << "Nomor polisi tidak boleh kosong: ";
        getline(cin, k->nomorPolisi);
    }

    cout << "\nJenis Kendaraan:" << endl;
    cout << "1. Motor" << endl;
    cout << "2. Mobil" << endl;

    do {
        cout << "Pilih Jenis Kendaraan: ";

        if (!(cin >> pilihan)) {
            cout << "Input harus berupa angka!" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = 0;
        } else {
            cin.ignore(1000, '\n');

            if (pilihan < 1 || pilihan > 2) {
                cout << "Pilihan tidak tersedia!" << endl;
            }
        }

    } while (pilihan < 1 || pilihan > 2);

    if (pilihan == 1) {
        k->jenisKendaraan = "Motor";
    } else {
        k->jenisKendaraan = "Mobil";
    }

    do {
        cout << "Masukkan Durasi Parkir (jam): ";

        if (!(cin >> k->durasi)) {
            cout << "Durasi harus berupa angka!" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            k->durasi = 0;
        } else {
            cin.ignore(1000, '\n');

            if (k->durasi < 1) {
                cout << "Durasi minimal 1 jam!" << endl;
            }
        }

    } while (k->durasi < 1);

    k->totalBiaya = hitungTarif(pilihan, k->durasi);

    cout << "\nData kendaraan berhasil disimpan!" << endl;
}

// Fungsi menampilkan tiket parkir
void tampilTiket(const Kendaraan *k) {
    cout << "\n================================" << endl;
    cout << "          TIKET PARKIR" << endl;
    cout << "================================" << endl;

    cout << "Nomor Polisi    : " << k->nomorPolisi << endl;
    cout << "Jenis Kendaraan : " << k->jenisKendaraan << endl;
    cout << "Durasi Parkir   : " << k->durasi << " jam" << endl;
    cout << "Total Biaya     : Rp" << k->totalBiaya << endl;

    cout << "================================" << endl;
    cout << "       TERIMA KASIH" << endl;
}

// Fungsi menampilkan rekap parkir
void tampilRekap(Kendaraan data[], int jumlah) {
    int totalPendapatan = 0;

    cout << "\n===== REKAP DATA PARKIR =====" << endl;

    if (jumlah == 0) {
        cout << "Belum ada data kendaraan!" << endl;
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << "\nKendaraan ke-" << i + 1 << endl;
        cout << "Nomor Polisi    : " << data[i].nomorPolisi << endl;
        cout << "Jenis Kendaraan : " << data[i].jenisKendaraan << endl;
        cout << "Durasi Parkir   : " << data[i].durasi << " jam" << endl;
        cout << "Total Biaya     : Rp" << data[i].totalBiaya << endl;

        totalPendapatan += data[i].totalBiaya;
    }

    cout << "\nJumlah Kendaraan : " << jumlah << endl;
    cout << "Total Pendapatan : Rp" << totalPendapatan << endl;
}

// Program utama
int main() {
    Kendaraan data[100];

    int jumlah = 0;
    int menu = 0;

    do {
        cout << "\n================================" << endl;
        cout << "      SISTEM PARKIR KENDARAAN" << endl;
        cout << "================================" << endl;
        cout << "1. Input Kendaraan" << endl;
        cout << "2. Tampilkan Tiket Parkir" << endl;
        cout << "3. Rekap Data Parkir" << endl;
        cout << "4. Keluar" << endl;
        cout << "================================" << endl;
        cout << "Pilih Menu: ";

        if (!(cin >> menu)) {
            cout << "Input harus berupa angka!" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            menu = 0;
            continue;
        }

        cin.ignore(1000, '\n');

        switch (menu) {
            case 1:
                if (jumlah < 100) {
                    inputKendaraan(&data[jumlah]);
                    jumlah++;
                } else {
                    cout << "Data parkir sudah penuh!" << endl;
                }
                break;

            case 2:
                if (jumlah > 0) {
                    tampilTiket(&data[jumlah - 1]);
                } else {
                    cout << "Belum ada kendaraan!" << endl;
                }
                break;

            case 3:
                tampilRekap(data, jumlah);
                break;

            case 4:
                cout << "Terima kasih telah menggunakan sistem parkir!" << endl;
                break;

            default:
                cout << "Menu tidak tersedia!" << endl;
        }

    } while (menu != 4);

    return 0;
}