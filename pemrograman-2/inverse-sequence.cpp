#include <iostream>
using namespace std;

const int MAX_SIZE = 100; 
void balikkanUrutanArray(int arr[], int size) {

    int kiri = 0;
    int kanan = size - 1;

    while (kiri < kanan) {
        int temp = arr[kiri];
        arr[kiri] = arr[kanan];
        arr[kanan] = temp;

        kiri++;
        kanan--;
    }
}

int main() {
    int N;
    cout << "Mau input berapa banyak angka? (Maks. " << MAX_SIZE << "): ";
    cin >> N;

    if (N <= 0 || N > MAX_SIZE) {
        cout << "Jumlah elemen tidak valid atau melebihi batas maksimal." << endl;
        return 1;
    }

    int angka[MAX_SIZE];

    cout << "Silakan masukkan " << N << " bilangan bulat (boleh negatif/nol):" << endl;
    for (int i = 0; i < N; ++i) {
        cout << "Angka ke-" << i + 1 << ": ";
        cin >> angka[i];
    }

    cout << "\nUrutan Awal Anda: [";
    for (int i = 0; i < N; ++i) {
        cout << angka[i] << (i < N - 1 ? ", " : "");
    }
    cout << "]" << endl;

    balikkanUrutanArray(angka, N);

    cout << "Urutan Setelah Dibalik: [";
    for (int i = 0; i < N; ++i) {
        cout << angka[i] << (i < N - 1 ? ", " : "");
    }
    cout << "]" << endl;

    return 0;
}