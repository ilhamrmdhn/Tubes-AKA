#include <iostream>
#include <fstream>
#include <chrono>
#include "sum.h"

using namespace std;
using namespace chrono;

int main() {
    ofstream file("hasil_runtime.csv");
    file << "n,Iteratif(ms),Rekursif(ms)\n";

    cout << "Analisis Perbandingan Algoritma Iteratif dan Rekursif\n";
    cout << "====================================================\n";

    int testN[] = {10, 100, 500, 1000, 2000, 3000, 4000, 5000};

    for (int n : testN) {
        // Iteratif
        auto startIter = high_resolution_clock::now();
        long long hasilIter = sumIterative(n);
        auto endIter = high_resolution_clock::now();
        double timeIter =
            duration<double, milli>(endIter - startIter).count();

        // Rekursif
        double timeRek = 0.0;
        long long hasilRek = 0;

        // Batas aman rekursi (anti stack overflow)
        if (n <= 5000) {
            auto startRek = high_resolution_clock::now();
            hasilRek = sumRecursive(n);
            auto endRek = high_resolution_clock::now();
            timeRek =
                duration<double, milli>(endRek - startRek).count();
        } else {
            timeRek = -1;
        }

        // Validasi hasil
        if (hasilIter != hasilRek && n <= 5000) {
            cout << "ERROR: Hasil tidak konsisten pada n = " << n << endl;
            return 1;
        }

        // Simpan ke CSV
        file << n << "," << timeIter << "," << timeRek << "\n";

        // Output console
        cout << "n = " << n
             << " | Iteratif: " << timeIter << " ms"
             << " | Rekursif: " << timeRek << " ms\n";
    }

    file.close();
    cout << "\nData berhasil disimpan ke hasil_runtime.csv\n";
    return 0;
}
