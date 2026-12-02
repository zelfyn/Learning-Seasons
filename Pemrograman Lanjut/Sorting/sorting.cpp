#include <iostream>
using namespace std;

void tukarValue(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}

void bubbleSort(int a[], int n, int &banding, int &tukar, bool tampil) {
    banding = 0;
    tukar = 0;

    for (int i = 0; i < n - 1; i++) {
        bool adaTukar = false;
        for (int j = 0; j < n - i - 1; j++) {
            banding++;
            if (a[j] > a[j + 1]) {
                tukarValue(a[j], a[j + 1]);
                tukar++;
                adaTukar = true;
            }
        }

        if (!adaTukar) break;
        
        if (tampil) {
            for (int k = 0; k < n; k++) {
                cout << a[k] << " ";
            }
            cout << endl;
        }
    }
}

void selectionSort(int a[], int n, int &banding, int &tukar, bool tampil) {
    banding = 0;
    tukar = 0;

    for (int i = 0; i < n - 1; i++) {
        int iMin = i;
        for (int j = i + 1; j < n; j++) {
            banding++;
            if (a[j] < a[iMin]) iMin = j;
        }

        if (iMin != i) {
            tukarValue(a[i], a[iMin]);
            tukar++;
        }

        if (tampil) {
            for (int k = 0; k < n; k++) {
                cout << a[k] << " ";
            }
            cout << endl;
        }
    }
}

void insertionSort(int a[], int n, int &banding, int &tukar, bool tampil) {
    banding = 0;
    tukar = 0;

    for (int i = 1; i < n; i++) {
        int kunci = a[i];
        int j = i - 1;

        while (j >= 0) {
            banding++;
            if (a[j] > kunci) {
                a[j + 1] = a[j];
                tukar++;
                j--;
            } else {
                break;
            }
        }

        a[j + 1] = kunci;

        if (tampil) {
            for (int k = 0; k < n; k++) {
                cout << a[k] << " ";
            }
            cout << endl;
        }
    }
}

int binSrc(int a[], int n, int key, int &iterasi) {
    int low = 0;
    int high = n - 1;
    iterasi = 0;

    while (low <= high) {
        iterasi++;
        int mid = low + (high - low) / 2;
        if (a[mid] == key) return mid;
        else if (key < a[mid]) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

int main() {
    int a[] = {9, 1, 6, 4, 8, 3, 10, 2, 7, 5};
    int B[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int C[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(a) / sizeof(a[0]);

    int temp[10];
    int banding, tukar;

    cout << "Data Awal: ";
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl << endl;

    for (int i = 0; i < n; i++) temp[i] = a[i];
    cout << "Bubble Sort:" << endl;
    bubbleSort(temp, n, banding, tukar, true);
    cout << endl;

    for (int i = 0; i < n; i++) temp[i] = a[i];
    cout << "Selection Sort:" << endl;
    selectionSort(temp, n, banding, tukar, true);
    cout << endl;

    for (int i = 0; i < n; i++) temp[i] = a[i];
    cout << "Insertion Sort:" << endl;
    insertionSort(temp, n, banding, tukar, true);
    cout << endl;

    cout << "=== HITUNG PERBANDINGAN & PERTUKARAN ===" << endl;

    cout << "[Bubble Sort]" << endl;
    for (int i = 0; i < n; i++) temp[i] = a[i];
    bubbleSort(temp, n, banding, tukar, false);
    cout << "Data Acak     -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl;

    for (int i = 0; i < n; i++) temp[i] = C[i];
    bubbleSort(temp, n, banding, tukar, false);
    cout << "Data Terurut  -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl;

    for (int i = 0; i < n; i++) temp[i] = B[i];
    bubbleSort(temp, n, banding, tukar, false);
    cout << "Data Terbalik -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl << endl;

    cout << "[Selection Sort]" << endl;
    for (int i = 0; i < n; i++) temp[i] = a[i];
    selectionSort(temp, n, banding, tukar, false);
    cout << "Data Acak     -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl;

    for (int i = 0; i < n; i++) temp[i] = C[i];
    selectionSort(temp, n, banding, tukar, false);
    cout << "Data Terurut  -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl;

    for (int i = 0; i < n; i++) temp[i] = B[i];
    selectionSort(temp, n, banding, tukar, false);
    cout << "Data Terbalik -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl << endl;

    cout << "[Insertion Sort]" << endl;
    for (int i = 0; i < n; i++) temp[i] = a[i];
    insertionSort(temp, n, banding, tukar, false);
    cout << "Data Acak     -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl;

    for (int i = 0; i < n; i++) temp[i] = C[i];
    insertionSort(temp, n, banding, tukar, false);
    cout << "Data Terurut  -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl;

    for (int i = 0; i < n; i++) temp[i] = B[i];
    insertionSort(temp, n, banding, tukar, false);
    cout << "Data Terbalik -> Perbandingan: " << banding << ", Pertukaran: " << tukar << endl << endl;

    // searching dengan algoritma Insertion
    cout << "=== SEARCHING ===" << endl;
    for (int i = 0; i < n; i++) temp[i] = a[i];
    insertionSort(temp, n, banding, tukar, false);

    cout << "Array terurut: ";
    for (int i = 0; i < n; i++) cout << temp[i] << " ";
    cout << endl;

    int key;
    cout << "Masukkan Nilai Yang Dicari : ";
    cin >> key;
    cout << endl;

    int iterasi = 0;
    int posisi = binSrc(temp, n, key, iterasi);

    cout << "Mencari nilai " << key << " -> ";
    if (posisi != -1) {
        cout << "Ditemukan di indeks ke-" << posisi << " (" << iterasi << " iterasi)" << endl;
    } else {
        cout << "Tidak ditemukan (" << iterasi << " iterasi)" << endl;
    }

    return 0;
}