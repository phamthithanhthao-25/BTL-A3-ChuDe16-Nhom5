#include <iostream>   // cout, cin, endl
#include <string>     // string
#include <vector>     // vector
#include <memory>     // unique_ptr, make_unique
#include <algorithm>  // sort
#include <iomanip>    // fixed, setprecision
#include <limits>     // numeric_limits
#include <ios>        // streamsize
// ===== LOP GIAM KHAO =====
class GiamKhao {
private:
    string ma;
    string ten;
    double trongSo;

public:
    GiamKhao(string m, string t, double ts) {
        ma = m;
        ten = t;
        trongSo = ts;
    }

    double getTrongSo() const {
        return trongSo;
    }

    // Hien thi ma va ten giam khao
    void xuat() const {
        cout << "Ma giam khao: " << ma << endl;
        cout << "Ten giam khao: " << ten << endl;
    }

    double chamDiem() {
        double diem;

        cout << "Giam khao " << ma << " - " << ten
             << " cham diem (0-10): ";

        while (!(cin >> diem) || diem < 0 || diem > 10) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nhap lai diem (0-10): ";
        }

        return diem;
    }
};

// ===== FACTORY TAO VONG THI =====
class VongThiFactory {
public:
    static unique_ptr<VongThi> taoVongThi(int loai) {
        if (loai == 1) {
            return make_unique<VongTracNghiem>();
        }

        if (loai == 2) {
            return make_unique<VongThucHanh>();
        }

        if (loai == 3) {
            return make_unique<VongChungKet>();
        }

        return nullptr;
    }
};

// ===== LOP QUAN LY CUOC THI =====
class GiaiThi {
private:
    vector<ThiSinh> ds;

public:
    void dangKy() {
        int n = nhapSoNguyen("Nhap so thi sinh: ", 1, 100);

        for (int i = 0; i < n; i++) {
            cout << "\nThi sinh " << i + 1 << endl;

            string ma = nhapChuoi("Ma thi sinh: ");
            string ten = nhapChuoi("Ten thi sinh: ");

            ds.push_back(ThiSinh(ma, ten));
        }
    }

    void nhapDiem(vector<GiamKhao>& dsGK,
                  CachTinhDiem& cach,
                  VongThi& vong) {

        vector<KetQua> dsKetQua;

        for (int i = 0; i < ds.size(); i++) {
            vector<double> dsDiem;

            cout << "\nThi sinh: " << ds[i].ten << endl;

            for (int j = 0; j < dsGK.size(); j++) {
                double diem = dsGK[j].chamDiem();

                dsDiem.push_back(diem);
            }

            double diemTongKet =
                vong.ChamDiem(dsDiem, cach);

            dsKetQua.push_back(
                KetQua(ds[i].ma, ds[i].ten, diemTongKet)
            );
        }

        xepHang(dsKetQua, vong);
    }

    // Xep hang + xu ly dieu kien di tiep (qua vong.ketLuan)
    void xepHang(vector<KetQua>& dsKetQua,
                 VongThi& vong) {

        sort(dsKetQua.begin(), dsKetQua.end());

        cout << "\n===== BANG XEP HANG =====\n";

        for (int i = 0; i < dsKetQua.size(); i++) {
            if (i == 0) {
                dsKetQua[i].hang = 1;
            }
            else if (dsKetQua[i].diem ==
                     dsKetQua[i - 1].diem) {

                dsKetQua[i].hang = dsKetQua[i - 1].hang;
            }
            else {
                dsKetQua[i].hang = i + 1;
            }

            cout << fixed << setprecision(2);

            cout << "\nMa thi sinh: " << dsKetQua[i].ma;
            cout << "\nTen thi sinh: " << dsKetQua[i].ten;
            cout << "\nHang: " << dsKetQua[i].hang;
            cout << "\nDiem: " << dsKetQua[i].diem;

            cout << "\nKet qua: "
                 << vong.ketLuan(
                     dsKetQua[i].diem,
                     dsKetQua[i].hang
                 );

            cout << "\n-------------------------\n";
        }
    }
};
