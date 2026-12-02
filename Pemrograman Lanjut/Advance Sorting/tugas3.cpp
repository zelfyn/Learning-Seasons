#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace std::chrono;

int bacaData(const string& fn, int a[], int maks) {
    ifstream in(fn);
    int n = 0;
    while (n < maks && in >> a[n]) n++;
    return n;
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int partisi(int a[], int low, int high) {
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] < pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pi = partisi(a, low, high);
        quickSort(a, low, pi - 1);
        quickSort(a, pi + 1, high);
    }
}

void gabung(int a[], int lo, int mid, int hi) {
    int* tmp = new int[hi - lo + 1];
    int i = lo, j = mid + 1, k = 0;
    while (i <= mid && j <= hi)
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi) tmp[k++] = a[j++];
    for (k = 0; k < hi - lo + 1; k++)
        a[lo + k] = tmp[k];
    delete[] tmp;
}

void mergeSort(int a[], int lo, int hi) {
    if (lo < hi) {
        int mid = (lo + hi) / 2;
        mergeSort(a, lo, mid);
        mergeSort(a, mid + 1, hi);
        gabung(a, lo, mid, hi);
    }
}

double ukurWaktu(int jenis, int asli[], int uji[], int n) {
    double total = 0;
    for (int r = 0; r < 3; r++) {
        copy(asli, asli + n, uji);
        auto t0 = steady_clock::now();
        if (jenis == 0) insertionSort(uji, n);
        else if (jenis == 1) quickSort(uji, 0, n - 1);
        else mergeSort(uji, 0, n - 1);
        auto t1 = steady_clock::now();
        total += duration<double, milli>(t1 - t0).count();
    }
    return total / 3.0;
}

int main() {
    string files[] = {"data_1000.txt", "data_10000.txt", "data_50000.txt"};
    int ukuran[] = {1000, 10000, 50000};
    string namaAlgo[] = {"Insertion", "Quick", "Merge"};
    double hasil[3][3];

    int* asli = new int[50000];
    int* uji = new int[50000];

    for (int col = 0; col < 3; col++) {
        int n = bacaData(files[col], asli, ukuran[col]);
        for (int row = 0; row < 3; row++) {
            hasil[row][col] = ukurWaktu(row, asli, uji, n);
        }
    }

    cout << fixed << setprecision(4);
    cout << left << setw(12) << "ms"
         << setw(14) << "1.000"
         << setw(14) << "10.000"
         << setw(14) << "50.000" << '\n';

    for (int row = 0; row < 3; row++) {
        cout << left << setw(12) << namaAlgo[row];
        for (int col = 0; col < 3; col++) {
            cout << setw(14) << hasil[row][col];
        }
        cout << '\n';
    }

    delete[] asli;
    delete[] uji;
    return 0;
}