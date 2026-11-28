#include <iostream>
#include <string>
using namespace std;

class Pengguna {
public:
    string nama;
    string email;
    string noHp;
    string alamat;

    void login() {
        cout << "Halo, " << nama << " berhasil login!" << endl;
    }
    void logout() {
        cout << nama << " berhasil logout" << endl;
    }
    void tampilkanProfil() {
        cout << "Nama  : " << nama << endl;
        cout << "Email : " << email << endl;
        cout << "No HP : " << noHp << endl;
    }
};

class Driver : public Pengguna {
public:
    string platNomor;
    string jenisKendaraan;
    bool statusOnline;
    double rating;
    int totalOrder;

    Driver() {
        statusOnline = true;
        rating = 5.0;
        totalOrder = 0;
    }

    void terimaOrder() {
        cout << "Driver " << nama << " menerima order!" << endl;
        totalOrder++;
    }

    void selesaikanOrder() {
        cout << "Order selesai oleh " << nama << endl;
    }

    void tampilkanDriver() {
        tampilkanProfil();
        cout << "Plat       : " << platNomor << endl;
        cout << "Kendaraan  : " << jenisKendaraan << endl;
        cout << "Rating     : " << rating << endl;
        cout << "Total Order: " << totalOrder << endl;
        cout << "Status     : " << (statusOnline ? "Online" : "Offline") << endl;
    }

    void beriRating(double r) {
        rating = (rating + r) / 2;
    }
};

class Kendaraan {
public:
    string merk;
    string warna;
    string platNomor;
    int tahun;

    void tampilkanKendaraan() {
        cout << merk << " - " << warna << " - " << platNomor << endl;
    }
};

class Layanan {
public:
    string jenisLayanan;
    int hargaPerKm;
    int jarakKm;

    int hitungHarga() {
        return hargaPerKm * jarakKm;
    }
};

class Pembayaran {
public:
    string metode;
    int totalHarga;
    string status;

    void bayar() {
        status = "LUNAS";
        cout << "Pembayaran Rp" << totalHarga << " via " << metode << " - " << status << endl;
    }

    void tampilkanStruk() {
        cout << "Metode : " << metode << endl;
        cout << "Total  : Rp" << totalHarga << endl;
        cout << "Status : " << status << endl;
    }
};

class Pesanan {
public:
    string idPesanan;
    string lokasiJemput;
    string lokasiTujuan;
    string namaPenumpang;

    Driver driver;
    Kendaraan kendaraan;
    Layanan layanan;
    Pembayaran pembayaran;

    void buatPesanan() {
        pembayaran.totalHarga = layanan.hitungHarga();
        cout << "\n===== PESANAN DIBUAT =====" << endl;
        cout << "ID Pesanan : " << idPesanan << endl;
        cout << "Penumpang  : " << namaPenumpang << endl;
        cout << "Dari       : " << lokasiJemput << endl;
        cout << "Ke         : " << lokasiTujuan << endl;
        cout << "Layanan    : " << layanan.jenisLayanan << endl;
        cout << "Jarak      : " << layanan.jarakKm << " Km" << endl;
        cout << "Harga      : Rp" << pembayaran.totalHarga << endl;
    }

    void jalankanPesanan() {
        driver.terimaOrder();
        cout << "Driver sedang menuju lokasi jemput..." << endl;
        cout << "Perjalanan " << lokasiJemput << " -> " << lokasiTujuan << " sedang berlangsung..." << endl;
        driver.selesaikanOrder();
        pembayaran.bayar();
        driver.beriRating(5.0);
        cout << "Rating driver sekarang: " << driver.rating << endl;
    }

    void tampilkanDetailLengkap() {
        cout << "\n===== DETAIL LENGKAP =====" << endl;
        cout << "--- DRIVER ---" << endl;
        driver.tampilkanDriver();
        cout << "\n--- KENDARAAN ---" << endl;
        kendaraan.tampilkanKendaraan();
        cout << "\n--- PEMBAYARAN ---" << endl;
        pembayaran.tampilkanStruk();
    }
};

int main() {
    Driver d1;
    d1.nama = "Muhsin";
    d1.email = "muhsin@gmail.com";
    d1.noHp = "08123456789";
    d1.platNomor = "DR 1234 XY";
    d1.jenisKendaraan = "Motor";

    Kendaraan k1;
    k1.merk = "Honda Beat";
    k1.warna = "Hitam";
    k1.platNomor = "DR 1234 XY";
    k1.tahun = 2023;

    Layanan l1;
    l1.jenisLayanan = "Ojek Motor";
    l1.hargaPerKm = 3000;
    l1.jarakKm = 5;

    Pembayaran p1;
    p1.metode = "E-Wallet";

    Pesanan order1;
    order1.idPesanan = "OJ001";
    order1.namaPenumpang = "Ahmad";
    order1.lokasiJemput = "Mataram";
    order1.lokasiTujuan = "Kampus UNRAM";
    order1.driver = d1;
    order1.kendaraan = k1;
    order1.layanan = l1;
    order1.pembayaran = p1;

    d1.login();
    order1.buatPesanan();
    order1.jalankanPesanan();
    order1.tampilkanDetailLengkap();
    d1.logout();

    cout << "\n\n===== PESANAN KEDUA =====" << endl;
    Pesanan order2;
    order2.idPesanan = "OJ002";
    order2.namaPenumpang = "Budi";
    order2.lokasiJemput = "Cakranegara";
    order2.lokasiTujuan = "Bandara";
    order2.driver = d1;
    order2.kendaraan = k1;
    order2.layanan.jenisLayanan = "Antar Barang";
    order2.layanan.hargaPerKm = 4000;
    order2.layanan.jarakKm = 10;
    order2.pembayaran.metode = "Tunai";
    order2.buatPesanan();
    order2.jalankanPesanan();

    return 0;
}
