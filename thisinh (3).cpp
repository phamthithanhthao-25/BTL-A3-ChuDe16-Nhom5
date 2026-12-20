#include "thisinh.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ==================== ThiSinh ====================

ThiSinh::ThiSinh() : conThi(true) {}

ThiSinh::~ThiSinh() {}

void ThiSinh::nhap() {
    maTS = nhapChuoi("Nhap ma : ");
    tenTS = nhapChuoi("Nhap ten : ");
}

void ThiSinh::xuat() const {
    cout << "Ma thi sinh: " << maTS << '\n';
    cout << "Ten thi sinh: " << tenTS << '\n';
    cout << "Tong diem: " << fixed << setprecision(2) << tongDiem() << '\n';
    cout << "Trang thai: " << (conThi ? "Con thi" : "Bi loai") << '\n';
}

double ThiSinh::tongDiem() const {
    double tong = 0;
    for (size_t i = 0; i < diemCacVong.size(); ++i) {
        tong += diemCacVong[i];
    }
    return tong;
}

bool ThiSinh::operator<(const ThiSinh& other) const {
    return tongDiem() > other.tongDiem();
}

// ==================== ThiSinhCaNhan ====================

string ThiSinhCaNhan::tenLoai() const {
    return "Ca nhan";
}

void ThiSinhCaNhan::nhap() {
    cout << "\n--- DANG KY THI SINH CA NHAN ---\n";
    ThiSinh::nhap();

    ngaySinh = nhapChuoi("Nhap ngay sinh: ");
    gioiTinh = nhapChuoi("Nhap gioi tinh: ");
    truongHoc = nhapChuoi("Nhap truong hoc: ");
}

void ThiSinhCaNhan::xuat() const {
    cout << "\nLoai thi sinh: " << tenLoai() << '\n';
    ThiSinh::xuat();
    cout << "Ngay sinh: " << ngaySinh << '\n';
    cout << "Gioi tinh: " << gioiTinh << '\n';
    cout << "Truong hoc: " << truongHoc << '\n';
}

// ==================== ThiSinhDoi ====================

string ThiSinhDoi::tenLoai() const {
    return "Thi sinh doi";
}

void ThiSinhDoi::nhap() {
    cout << "\n--- DANG KY THI SINH DOI ---\n";
    ThiSinh::nhap();

    int n = nhapSoNguyen("Nhap so luong thanh vien (lon hon 0): ", 1, 100);
    danhSachThanhVien.clear();

    for (int i = 0; i < n; ++i) {
        cout << "Thanh vien " << i + 1 << " - ";
        string ten = nhapChuoi("Nhap ten: ");
        danhSachThanhVien.push_back(ten);
    }
}

void ThiSinhDoi::xuat() const {
    cout << "\nLoai thi sinh: " << tenLoai() << '\n';
    ThiSinh::xuat();
    cout << "Danh sach thanh vien:\n";
    for (size_t i = 0; i < danhSachThanhVien.size(); ++i)
        cout << i + 1 << ". " << danhSachThanhVien[i] << '\n';
}
