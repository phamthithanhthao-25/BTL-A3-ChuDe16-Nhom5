#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <cmath>
#include <utility>

using namespace std;

// Ham nhap chuoi khong de trong
string nhapChuoi(string tb) {
    string s;

    while (true) {
        cout << tb;
        getline(cin >> ws, s);

        if (s.find_first_not_of(" \t") == string::npos) {
            cout << "Khong duoc de trong! Nhap lai.\n";
        } else {
            return s;
        }
    }
}

// Ham nhap so nguyen co gioi han toi thieu
int nhapSoNguyen(string tb, int min) {
    int x;
    string s;

    while (true) {
        cout << tb;
        getline(cin >> ws, s);

        stringstream ss(s);
        char thua;

        if (ss >> x && !(ss >> thua) && x >= min) {
            return x;
        }

        cout << "Gia tri khong hop le! Nhap lai.\n";
    }
}

// Ham nhap so thuc trong khoang
double nhapSoThuc(string tb, double min, double max) {
    double x;
    string s;

    while (true) {
        cout << tb;
        getline(cin >> ws, s);

        stringstream ss(s);
        char thua;

        if (ss >> x && !(ss >> thua) &&
            isfinite(x) && x >= min && x <= max) {
            return x;
        }

        cout << "Gia tri phai tu " << min
             << " den " << max << "! Nhap lai.\n";
    }
}

// LOP CO SO TRUU TUONG
class VongThiCoSo {
protected:
    string maVong;
    string tenVong;
    int thoiGian;
    double diemToiDa;

public:
    VongThiCoSo() {
        thoiGian = 0;
        diemToiDa = 10;
    }

    virtual ~VongThiCoSo() {}

    virtual string loaiVong() const = 0;

    virtual void nhap() {
        cout << "\nNhap thong tin " << loaiVong() << endl;

        maVong = nhapChuoi("Nhap ma vong: ");
        tenVong = nhapChuoi("Nhap ten vong: ");
        thoiGian = nhapSoNguyen("Nhap thoi gian (phut): ", 1);
        diemToiDa = nhapSoThuc("Nhap diem toi da: ", 0.01, 10);
    }

    virtual void xuat() const {
        cout << "Ma vong: " << maVong << endl;
        cout << "Ten vong: " << tenVong << endl;
        cout << "Loai vong: " << loaiVong() << endl;
        cout << "Thoi gian: " << thoiGian << " phut\n";
        cout << "Diem toi da: " << diemToiDa << endl;
    }

    double layDiemToiDa() const {
        return diemToiDa;
    }
};

// LOP KE THUA: VONG TRAC NGHIEM
class VongTracNghiem : public VongThiCoSo {
private:
    int soCauHoi;
    double diemMoiCau;

public:
    string loaiVong() const override {
        return "VONG TRAC NGHIEM";
    }

    void nhap() override {
        VongThiCoSo::nhap();

        soCauHoi = nhapSoNguyen("Nhap so cau hoi: ", 1);

        // Tong diem cua tat ca cau hoi khong vuot diem toi da
        double diemMax = diemToiDa / soCauHoi;
        diemMoiCau = nhapSoThuc(
            "Nhap diem moi cau: ", 0.000001, diemMax);
    }

    void xuat() const override {
        VongThiCoSo::xuat();
        cout << "So cau hoi: " << soCauHoi << endl;
        cout << "Diem moi cau: " << diemMoiCau << endl;
    }
};

// LOP KE THUA: VONG THUC HANH
class VongThucHanh : public VongThiCoSo {
private:
    string tenBaiThucHanh;
    string yeuCauBaiThi;
    int thoiGianLamBai;

public:
    string loaiVong() const override {
        return "VONG THUC HANH";
    }

    void nhap() override {
        VongThiCoSo::nhap();

        tenBaiThucHanh = nhapChuoi("Nhap ten bai thuc hanh: ");
        thoiGianLamBai = nhapSoNguyen(
            "Nhap thoi gian lam bai (phut): ", 1);
        yeuCauBaiThi = nhapChuoi("Nhap yeu cau bai thi: ");
    }

    void xuat() const override {
        VongThiCoSo::xuat();
        cout << "Ten bai thuc hanh: " << tenBaiThucHanh << endl;
        cout << "Thoi gian lam bai: " << thoiGianLamBai << " phut\n";
        cout << "Yeu cau: " << yeuCauBaiThi << endl;
    }
};

// LOP KE THUA: VONG CHUNG KET
class VongChungKet : public VongThiCoSo {
private:
    string hinhThucThi;
    int soGiamKhao;
    string tieuChiDanhGia;

public:
    string loaiVong() const override {
        return "VONG CHUNG KET";
    }

    void nhap() override {
        VongThiCoSo::nhap();

        hinhThucThi = nhapChuoi("Nhap hinh thuc thi: ");
        soGiamKhao = nhapSoNguyen("Nhap so giam khao: ", 1);
        tieuChiDanhGia = nhapChuoi("Nhap tieu chi danh gia: ");
    }

    void xuat() const override {
        VongThiCoSo::xuat();
        cout << "Hinh thuc thi: " << hinhThucThi << endl;
        cout << "So giam khao: " << soGiamKhao << endl;
        cout << "Tieu chi: " << tieuChiDanhGia << endl;
    }
};

// LOP QUAN LY VONG THI
class QuanLyVongThi {
private:
    vector<unique_ptr<VongThiCoSo> > dsVongThi;

public:
    void themVong(unique_ptr<VongThiCoSo> vong) {
        if (vong != nullptr) {
            dsVongThi.push_back(move(vong));
        }
    }

    void nhapDanhSach() {
        int chon;

        do {
            cout << "\n===== QUAN LY VONG THI =====";
            cout << "\n1. Vong trac nghiem";
            cout << "\n2. Vong thuc hanh";
            cout << "\n3. Vong chung ket";
            cout << "\n0. Thoat";

            chon = nhapSoNguyen("\nChon (0 - 3): ", 0);

            if (chon > 3) {
                cout << "Lua chon khong hop le!\n";
                continue;
            }

            unique_ptr<VongThiCoSo> vong;

            if (chon == 1) {
                vong.reset(new VongTracNghiem);
            } else if (chon == 2) {
                vong.reset(new VongThucHanh);
            } else if (chon == 3) {
                vong.reset(new VongChungKet);
            } else {
                break;
            }

            vong->nhap();
            themVong(move(vong));

        } while (chon != 0);
    }

    void xuatDanhSach() const {
        if (dsVongThi.empty()) {
            cout << "Danh sach vong thi rong!\n";
            return;
        }

        for (size_t i = 0; i < dsVongThi.size(); i++) {
            cout << "\n--- VONG THI " << i + 1 << " ---\n";
            dsVongThi[i]->xuat();
        }
    }
};

int main() {
    QuanLyVongThi ql;

    ql.nhapDanhSach();

    cout << "\n========== DANH SACH VONG THI ==========\n";
    ql.xuatDanhSach();

    return 0;
}
