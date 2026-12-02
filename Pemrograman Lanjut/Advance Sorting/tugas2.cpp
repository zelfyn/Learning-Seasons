#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

int bacaData(const string& fn, int a[], int maks) {
    ifstream in(fn);
    int n = 0;
    while (n < maks && in >> a[n]) n++;
    return n;
}

void simpanData(const string& fn, int a[], int n) {
    ofstream out(fn);
    for (int i = 0; i < n; i++)
        out << a[i] << '\n';
}

bool cekTerurut(int a[], int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return false;
    return true;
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

int main() {
    int* asli = new int[1000];
    int* uji = new int[1000];

    int n = bacaData("data_1000.txt", asli, 1000);

    cout << boolalpha;

    copy(asli, asli + n, uji);
    quickSort(uji, 0, n - 1);
    cout << "Quick Sort terurut: " << cekTerurut(uji, n) << '\n';
    simpanData("hasil_quick.txt", uji, n);

    copy(asli, asli + n, uji);
    mergeSort(uji, 0, n - 1);
    cout << "Merge Sort terurut: " << cekTerurut(uji, n) << '\n';
    simpanData("hasil_merge.txt", uji, n);

    delete[] asli;
    delete[] uji;
    return 0;
}
