#include "VongThi.h"
#include <iostream>
#include <cstddef>

using namespace std;

// ==================== LOP VONG THI ====================

VongThi::VongThi() : thoiGian(0), diemToiDa(10.0), diemDat(7.0) {}

string VongThi::goiYNhap() const {
    return "";
}

double VongThi::quyDoiDiem(double diemNhap) const {
    if (diemNhap < 0 || diemNhap > diemToiDa) return -1;
    return diemNhap;
}

void VongThi::nhap() {
    cout << "\nNhap thong tin vong thi\n";

    maVong = nhapChuoi("Ma vong: ");
    tenVong = nhapChuoi("Ten vong: ");
    thoiGian = nhapSoNguyen("Thoi gian (phut): ", 1, 1000);
    diemDat = nhapSoThuc("Nhap diem dat: ", 0, 10.0);
}

void VongThi::xuat() const {
    cout << "Ma vong: " << maVong << endl;
    cout << "Ten vong: " << tenVong << endl;
    cout << "Loai vong: " << loaiVong() << endl;
    cout << "Thoi gian: " << thoiGian << " phut\n";
    cout << "Diem toi da: " << diemToiDa << '\n';
    cout << "Diem dat: " << diemDat << '\n';
}

double VongThi::ChamDiem(const vector<double>& diem,
                         CachTinhDiem& cach) const {
    return cach.tinh(diem);
}

bool VongThi::DieuKienDi(double diem, int hang) const {
    return diem >= diemDat;
}

string VongThi::ketLuan(double diem, int hang) const {
    if (DieuKienDi(diem, hang)) {
        return "DUOC DI TIEP";
    }

    return "BI LOAI";
}

string VongThi::getTen() const {
    return tenVong;
}

// ==================== VongTracNghiem ====================

VongTracNghiem::VongTracNghiem()
    : soCauHoi(0), thoiGianLamBai(0), diemMoiCau(1) {}

string VongTracNghiem::loaiVong() const {
    return "VONG TRAC NGHIEM";
}

string VongTracNghiem::goiYNhap() const {
    return " (so cau dung)";
}

void VongTracNghiem::nhap() {
    VongThi::nhap();

    soCauHoi = nhapSoNguyen("Nhap so cau hoi: ", 1, 1000);
    thoiGianLamBai = nhapSoNguyen("Nhap thoi gian lam bai (phut): ", 1, 1000);
    diemMoiCau = nhapSoThuc("Nhap diem moi cau: ", 0.1, 10.0);

    diemToiDa = soCauHoi * diemMoiCau;
}

void VongTracNghiem::xuat() const {
    VongThi::xuat();
    cout << "So cau hoi: " << soCauHoi << '\n';
    cout << "Thoi gian lam bai: " << thoiGianLamBai << " phut\n";
    cout << "Diem moi cau: " << diemMoiCau << '\n';
    cout << "Nhap diem cho thi sinh bang SO CAU TRA LOI DUNG.\n";
}

double VongTracNghiem::quyDoiDiem(double soCauDung) const {
    if (soCauDung < 0 || soCauDung > soCauHoi ||
        soCauDung != static_cast<int>(soCauDung)) return -1;
    return soCauDung * diemMoiCau;
}

bool VongTracNghiem::DieuKienDi(double diem, int hang) const {
    return true; // Chua loai o vong trac nghiem
}

// ==================== VongThucHanh ====================

VongThucHanh::VongThucHanh() : thoiGianLamBai(0) {}

string VongThucHanh::loaiVong() const {
    return "VONG THUC HANH";
}

// Ghi de de goi lai cach cham diem cua VongThi (khong dung so cau dung cua VongTracNghiem)
string VongThucHanh::goiYNhap() const {
    return VongThi::goiYNhap();
}

double VongThucHanh::quyDoiDiem(double diemNhap) const {
    return VongThi::quyDoiDiem(diemNhap);
}

void VongThucHanh::nhap() {
    VongThi::nhap();

    tenBai = nhapChuoi("Ten bai thuc hanh: ");
    thoiGianLamBai = nhapSoNguyen("Thoi gian lam bai (phut): ", 1, 1000);
    yeuCau = nhapChuoi("Yeu cau bai thi: ");
}

void VongThucHanh::xuat() const {
    VongThi::xuat();

    cout << "Ten bai: " << tenBai << endl;
    cout << "Thoi gian lam bai: " << thoiGianLamBai << " phut\n";
    cout << "Yeu cau: " << yeuCau << endl;
}

// Xet TOP 10 sau ca hai vong dau
bool VongThucHanh::DieuKienDi(double diem, int hang) const {
    return true;
}

// ==================== VongChungKet ====================

VongChungKet::VongChungKet() : soGiamKhao(1) {}

string VongChungKet::loaiVong() const {
    return "VONG CHUNG KET";
}

void VongChungKet::nhap() {
    VongThi::nhap();

    hinhThuc = nhapChuoi("Hinh thuc thi: ");
    soGiamKhao = nhapSoNguyen("So giam khao: ", 1, 20);
    tieuChi = nhapChuoi("Tieu chi danh gia: ");
}

void VongChungKet::xuat() const {
    VongThi::xuat();

    cout << "Hinh thuc thi: " << hinhThuc << endl;
    cout << "So giam khao: " << soGiamKhao << endl;
    cout << "Tieu chi: " << tieuChi << endl;
}

bool VongChungKet::DieuKienDi(double diem, int hang) const {
    return diem >= diemDat;
}

string VongChungKet::ketLuan(double diem, int hang) const {
    if (DieuKienDi(diem, hang)) {
        return "DAT CHUNG KET";
    }

    return "CHUA DAT";
}

// ==================== FACTORY TAO VONG THI ====================

VongThi* VongThiFactory::taoVongThi(int loai) {
    if (loai == 1) return new VongTracNghiem();
    if (loai == 2) return new VongThucHanh();
    if (loai == 3) return new VongChungKet();
    return NULL;
}