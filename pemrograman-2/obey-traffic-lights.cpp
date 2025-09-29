#include <iostream>
#include <string>
using namespace std;

// Durasi APILL
const int DURATION_HIJAU = 20;
const int DURATION_KUNING = 3;
const int DURATION_MERAH = 80;
const int TOTAL_SIKLUS = DURATION_HIJAU + DURATION_KUNING + DURATION_MERAH; // 103 detik
const int WAKTU_MULAI_HIJAU = 25; // Titik waktu di mana Hijau SIKLUS PERTAMA dimulai

string tentukanWarnaLampu(int t) {
    // Menggunakan modulus (t - WAKTU_MULAI) untuk menyesuaikan dengan t=0 pada awal Hijau
    int t_relatif = (t - WAKTU_MULAI_HIJAU) % TOTAL_SIKLUS;
    
    if (t_relatif < 0) {
        t_relatif += TOTAL_SIKLUS;
    }

    string warna;
    int batas_hijau = DURATION_HIJAU; // 20
    int batas_kuning = DURATION_HIJAU + DURATION_KUNING; // 23

    if (t_relatif < batas_hijau) { 
        // 0 <= t_relatif < 20
        warna = "Hijau";
        cout << "Detik ke-" << t << " | Posisi Relatif (t'): " << t_relatif 
             << " | Warna: " << warna << " (Rentang Siklus: 0 - " << batas_hijau - 1 << ")" << endl;
    } else if (t_relatif < batas_kuning) {
        // 20 <= t_relatif < 23
        warna = "Kuning";
        cout << "Detik ke-" << t << " | Posisi Relatif (t'): " << t_relatif 
             << " | Warna: " << warna << " (Rentang Siklus: " << batas_hijau << " - " << batas_kuning - 1 << ")" << endl;
    } else { 
        // 23 <= t_relatif < 103
        warna = "Merah";
        cout << "Detik ke-" << t << " | Posisi Relatif (t'): " << t_relatif 
             << " | Warna: " << warna << " (Rentang Siklus: " << batas_kuning << " - " << TOTAL_SIKLUS - 1 << ")" << endl;
    }

    return warna;
}

int main() {
    cout << "APILL (Siklus: " << TOTAL_SIKLUS << " detik)" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "Hijau: 0-19s | Kuning: 20-22s | Merah: 23-102s (Relatif)" << endl;
    cout << "Siklus Pertama Hijau Dimulai PADA DETIK KE-25." << endl;
    cout << "============================================================" << endl;

    int detik[] = {80, 135, 150, 212};
    int jumlah_detik = sizeof(detik) / sizeof(detik[0]);

    for (int i = 0; i < jumlah_detik; ++i) {
        tentukanWarnaLampu(detik[i]);
    }

    return 0;
}