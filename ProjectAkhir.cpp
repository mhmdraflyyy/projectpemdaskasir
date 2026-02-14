#include<iostream>
#include<fstream>
using namespace std;

struct Menu{
    string nama;
    int harga;
};

int hitungTotal(int kategori, int pil, int jumlah, Menu makanan[], Menu minuman[]) {
    int harga = 0;

    if (kategori == 1) {
        harga = makanan[pil - 1].harga;
    } else if (kategori == 2) {
        harga = minuman[pil - 1].harga;
    }

    return harga * jumlah;
}

int main(){

    cout << "=========================\n";
    cout << "       Nesa Cafe\n";
    cout << "=========================\n";

    Menu makanan[10]{
        {"Nasi Goreng\t\t", 21000},
        {"Ayam Geprek\t\t", 16000},
        {"Mie Goreng\t\t", 13000},
        {"Kentang Goreng\t", 15000},
        {"Beef Steak\t\t", 50000},
        {"Dimsum\t\t", 12000},
        {"Cireng\t\t", 15000},
        {"Donut\t\t", 15000},
        {"Sandwich\t\t", 35000},
        {"Pisang Coklat\t", 15000},
    };

    Menu minuman[10]{
        {"Kopi Aren\t\t", 18000},
        {"Kopi Susu\t\t", 15000},
        {"Americano\t\t", 15000},
        {"Capuccino\t\t", 18000},
        {"Matcha\t\t", 15000},
        {"Coklat\t\t", 15000},
        {"Coffe Latte\t\t", 18000},
        {"Es Teh\t\t", 8000},
        {"Lemon tea\t\t", 12000},
        {"Air mineral\t\t",5000},
    };

    string namaPesanan[100];
    int jumlahPesanan[100];
    int totalPesanan[100];
    int index = 0;

    int pil, jumlah, kategori;
    char lagi = 'y';

    int totalSemua = 0;

    while (lagi == 'y' || lagi == 'Y')
    {
        cout << endl;
        cout << "Pilih Kategori:\n";
        cout << "1. Makanan\n";
        cout << "2. Minuman\n";
        cout << "Masukkan Kategori: ";
        cin >> kategori;

        if (kategori == 1) {

            cout << "       --- Menu Makanan ---\n";
            for (int i = 0; i < 10; i++){
                cout << i + 1 << ". " << makanan[i].nama << " - Rp." << makanan[i].harga << endl;
            }

            cout << "Masukkan Pilihan Menu: ";
            cin >> pil;
            if (pil < 1 || pil > 10) {
                cout << "Pilihan tidak valid!" << endl;
                continue;
            }

            cout << "Masukkan Jumlah Pesanan: ";
            cin >> jumlah;
            if (jumlah <= 0) {
                cout << "Jumlah tidak valid!" << endl;
                continue;
            }

            int total = hitungTotal(kategori, pil, jumlah, makanan, minuman);
            totalSemua += total;

            namaPesanan[index] = makanan[pil - 1].nama;
            jumlahPesanan[index] = jumlah;
            totalPesanan[index] = total;
            index++;

            cout << "Total pesanan ini: Rp." << total << endl;

            cout << "Apakah ingin memesan lagi? (y/n): ";
            cin >> lagi;
        } 

        else if (kategori == 2) {

            cout << "\n       --- Menu Minuman ---\n";
            for (int i = 0; i < 10; i++) {
                cout << i + 1 << ". " << minuman[i].nama << " - Rp." << minuman[i].harga << endl;
            }

            cout << "Masukkan Pilihan Menu: ";
            cin >> pil;
            if (pil < 1 || pil > 10) {
                cout << "Pilihan tidak valid!" << endl;
                continue;
            }

            cout << "Masukkan Jumlah Pesanan: ";
            cin >> jumlah;
            if (jumlah <= 0) {
                cout << "Jumlah tidak valid!" << endl;
                continue;
            }

            int total = hitungTotal(kategori, pil, jumlah, makanan, minuman);
            totalSemua += total;

            namaPesanan[index] = minuman[pil - 1].nama;
            jumlahPesanan[index] = jumlah;
            totalPesanan[index] = total;
            index++;

            cout << "Total pesanan ini: Rp." << total << endl;

            cout << "Apakah ingin memesan lagi? (y/n): ";
            cin >> lagi;

        } else {
            cout << "Kategori tidak valid!" << endl;
            continue;
        }
    }


    cout << "\n========================================\n";
    cout << "             NOTA PESANAN\n";
    cout << "========================================\n";

    for (int i = 0; i < index; i++) {
        cout << i+1 << ". " << namaPesanan[i] << " x" << jumlahPesanan[i] << " = Rp." << totalPesanan[i] << endl;
    }

    cout << "----------------------------------------\n";
    cout << "Total Semua Pesanan: Rp." << totalSemua << endl;

    int diskon = 0;
    if (totalSemua >= 100000) {
        diskon = totalSemua * 7/100;      
        cout << "Diskon 7%\t: -Rp." << diskon << endl;
    } else {
        cout << "Diskon\t: Rp.0" << endl;
    }

    int totalBayar = totalSemua - diskon;

    cout << "Total Bayar\t: Rp." << totalBayar << endl;
    cout << "========================================\n";


    ofstream file("nota.txt");
    file << "=========== NOTA PESANAN ===========" << endl;

    for (int i = 0; i < index; i++) {
        file << i+1 << ". " << namaPesanan[i]<< " x" << jumlahPesanan[i]<< " = Rp." << totalPesanan[i] << endl;
    }

    file << "------------------------------------" << endl;
    file << "Total Semua Pesanan : Rp." << totalSemua << endl;
    file << "Diskon\t\t: Rp." << diskon << endl;
    file << "Total Bayar\t\t: Rp." << totalBayar << endl;
    file << "====================================" << endl;
    file.close();

    cout << "\nNota berhasil disimpan ke file: nota.txt\n";

    return 0;
}