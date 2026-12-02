#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double f(double x) {
    return sqrt(x) + pow(x, 2); 
}

double f_prime(double x) {
    return 1 / (2 * sqrt(x)) + 2 * x;
}

int main() {
    double min, max, h;

    cout << "f(x) = x^1/2 + x2" << endl;
    cout << "f'(x) = 1/(2x^1/2) + 2x" << endl;

    cout << "Masukkan Batas Bawah : ";
    cin >> min;
    cout << endl;
    
    cout << "Masukkan Batas Atas : ";
    cin >> max;
    cout << endl;

    cout << "Masukkan H : ";
    cin >> h;
    cout << endl;

    if (h <= 0 || min > max ) {
        cout << "gagal kamu mas" << endl;
        return 1;
    }

    cout << "\n---------------------------------------------------------------------------" << endl;
    cout << setw(10) << "x"
         << setw(16) << "f(x)"
         << setw(18) << "Numerik f'(x)"
         << setw(18) << "Analitik f'(x)"
         << setw(13) << "Galat" << endl;
    cout << "---------------------------------------------------------------------------" << endl;

    cout << "---------------------------------------------------------------------------" << endl;
    for (double x = min; x <= max ; x += h) {
        double fx = f(x);
        double numerik = (f(x) - f(x - h)) / h;
        double analitik = f_prime(x);
        double galat = fabs(numerik - analitik);

        cout << setw(10) << x
             << setw(16) << fx
             << setw(18) << numerik
             << setw(18) << analitik
             << setw(13) << galat << endl;
    }

    cout << "---------------------------------------------------------------------------" << endl;

    return 0;
}