#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

void buatData(const string& fn, int n) {
    ofstream out(fn);
    srand(42);
    for (int i = 0; i < n; i++)
        out << rand() % 100000 << '\n';
}

int bacaData(const string& fn, int a[], int maks) {
    ifstream in(fn);
    int n = 0;
    while (n < maks && in >> a[n]) n++;
    return n;
}

int main() {
    buatData("data_1000.txt", 1000);
    buatData("data_10000.txt", 10000);
    buatData("data_50000.txt", 50000);

    int* asli = new int[50000];

    int jumlahTerbaca = bacaData("data_50000.txt", asli, 50000);

    cout << "Jumlah data terbaca: " << jumlahTerbaca << '\n';
    cout << "10 data pertama: ";
    for (int i = 0; i < 10 && i < jumlahTerbaca; i++) {
        cout << asli[i] << " ";
    }
    cout << '\n';

    delete[] asli;
    return 0;
}