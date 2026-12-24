#include "TienIch.h"
#include <iostream>
#include <limits>
#include <cstdlib>

using namespace std;

// ==================== HAM NHAP DU LIEU (tu QuanLyCuocThi) ====================

string nhapChuoi(string thongBao) {
    string s;
    cout << thongBao;
    getline(cin >> ws, s);
    return s;
}

int nhapSoNguyen(string thongBao, int min, int max) {
    int x;
    cout << thongBao;

    while (!(cin >> x) || x < min || x > max) {
        if (cin.eof()) exit(0);   // het du lieu nhap -> tranh lap vo han
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhap lai: ";
    }
    return x;
}

double nhapSoThuc(string thongBao, double min, double max) {
    double x;
    cout << thongBao;

    while (!(cin >> x) || x < min || x > max) {
        if (cin.eof()) exit(0);   // het du lieu nhap -> tranh lap vo han
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhap lai: ";
    }
    return x;
}
