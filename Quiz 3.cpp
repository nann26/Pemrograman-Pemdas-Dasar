#include <iostream>
#include <string>
using namespace std;

class Buku {
private:
    string kode;
    string judul;
    double tarif;

public:
    Buku(string k, string j, double t)
        : kode(k), judul(j), tarif(t) {}

    string getKodeBuku() const { return kode; }
    string getJudulBuku() const { return judul; }
    double getTarifBuku() const { return tarif; }

    bool setTarifBuku(double t) {
        if (t <= 0) {
            return false;
        }
        tarif = t;
        return true;
    }
};

class Peminjaman {
private:
    string id;
    const Buku* bukuDipinjam;
    int lamaPinjam;

public:
    Peminjaman(string i, const Buku* b, int lama)
        : id(i), bukuDipinjam(b), lamaPinjam(lama) {}

    string getIdPeminjaman() const { return id; }
    const Buku* getBuku() const { return bukuDipinjam; }
    int getLamaPinjam() const { return lamaPinjam; }

    bool setLamaPinjam(int lama) {
        if (lama < 1) {
            return false;
        }
        lamaPinjam = lama;
        return true;
    }

    double hitungTotal() const {
        return bukuDipinjam->getTarifBuku() * lamaPinjam;
    }

    double hitungDiskon() const {
        return hitungTotal() >= 50000 ? hitungTotal() * 0.10 : 0;
    }

    double hitungBayar() const {
        return hitungTotal() - hitungDiskon();
    }
};

void tampilkanDataPeminjam(const Peminjaman& p, int nomor) {
    cout << "\nData peminjam ke-" << nomor << '\n'
         << "Kode buku       : " << p.getBuku()->getKodeBuku() << '\n'
         << "Judul buku      : " << p.getBuku()->getJudulBuku() << '\n'
         << "Tarif per hari  : Rp" << p.getBuku()->getTarifBuku() << '\n'
         << "ID peminjaman   : " << p.getIdPeminjaman() << '\n'
         << "Lama pinjam     : " << p.getLamaPinjam() << " hari\n";
}

void tampilkanStruk(const Peminjaman& p) {
    cout << "\n=== STRUK PEMINJAMAN ===\n"
         << "ID peminjaman : " << p.getIdPeminjaman() << '\n'
         << "Kode buku     : " << p.getBuku()->getKodeBuku() << '\n'
         << "Nama buku     : " << p.getBuku()->getJudulBuku() << '\n'
         << "Lama pinjam   : " << p.getLamaPinjam() << " hari\n"
         << "Total         : Rp" << p.hitungTotal() << '\n'
         << "Diskon        : Rp" << p.hitungDiskon() << '\n'
         << "Bayar         : Rp" << p.hitungBayar() << '\n';
}

int main() {
    Buku daftarBuku[3] = {
        Buku("BO1", "Algoritma", 2000),
        Buku("BO2", "Pemrograman", 3000),
        Buku("BO3", "Jaringan", 2500)
    };

    int jumlahPeminjaman;
    cout << "Masukkan jumlah peminjaman: ";
    cin >> jumlahPeminjaman;

    while (jumlahPeminjaman < 1) {
        cout << "Jumlah peminjaman minimal 1. Masukkan lagi: ";
        cin >> jumlahPeminjaman;
    }

    Peminjaman** daftarPeminjaman = new Peminjaman*[jumlahPeminjaman];

    for (int i = 0; i < jumlahPeminjaman; i++) {
        string id, kode;
        int lama;
        const Buku* bukuDipinjam = nullptr;

        cout << "\nPeminjaman ke-" << i + 1 << '\n';
        cout << "Masukkan ID peminjaman: ";
        cin >> id;

        while (bukuDipinjam == nullptr) {
            cout << "Masukkan kode buku (BO1/BO2/BO3): ";
            cin >> kode;

            for (int j = 0; j < 3; j++) {
                if (daftarBuku[j].getKodeBuku() == kode) {
                    bukuDipinjam = &daftarBuku[j];
                    break;
                }
            }

            if (bukuDipinjam == nullptr) {
                cout << "Kode buku tidak ditemukan. Coba lagi.\n";
            }
        }

        cout << "Masukkan lama pinjam (hari): ";
        cin >> lama;

        while (lama < 1) {
            cout << "Lama pinjam minimal 1 hari. Masukkan lagi: ";
            cin >> lama;
        }

        daftarPeminjaman[i] = new Peminjaman(id, bukuDipinjam, lama);
    }

    cout << "\nJumlah peminjam: " << jumlahPeminjaman << '\n';

    for (int i = 0; i < jumlahPeminjaman; i++) {
        tampilkanDataPeminjam(*daftarPeminjaman[i], i + 1);
        tampilkanStruk(*daftarPeminjaman[i]);
    }

    string kodeCari;
    cout << "\n=== PENCARIAN BUKU ===\n"
         << "Masukkan kode buku yang dicari: ";
    cin >> kodeCari;

    bool ditemukan = false;
    for (int i = 0; i < 3; i++) {
        if (daftarBuku[i].getKodeBuku() == kodeCari) {
            cout << "Buku " << kodeCari << " ditemukan: "
                 << daftarBuku[i].getJudulBuku() << '\n';
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        cout << "Buku " << kodeCari << " tidak ditemukan.\n";
    }

    for (int i = 0; i < jumlahPeminjaman; i++) {
        delete daftarPeminjaman[i];
    }
    delete[] daftarPeminjaman;

    bool ujiTarif = !daftarBuku[0].setTarifBuku(-500);
    cout << "[error] setTarif(-500) buku pertama: "
     << (ujiTarif ? "tarif ditolak" : "GAGAL") << '\n';

    bool ujiLamaPinjam = !daftarPeminjaman[0]->setLamaPinjam(0);
    cout << "[error] setLamaPinjam(0) peminjam pertama: "
     << (ujiLamaPinjam ? "lama pinjam ditolak" : "GAGAL") << '\n';

    return 0;
}
