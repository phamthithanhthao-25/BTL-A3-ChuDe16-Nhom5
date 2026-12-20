#pragma once

#include <iostream>   // cout, cin, endl
#include <string>     // string
#include <vector>     // vector
#include <memory>     // unique_ptr, make_unique
#include <algorithm>  // sort
#include <iomanip>    // fixed, setprecision
#include <limits>     // numeric_limits
#include <ios>        // streamsize

// Cac header can thiet (bo comment va sua ten file cho dung voi project cua ban):
// #include "ThiSinh.h"       // ThiSinh, KetQua
// #include "VongThi.h"       // VongThi, VongTracNghiem, VongThucHanh, VongChungKet
// #include "CachTinhDiem.h"  // CachTinhDiem
// #include "TienIch.h"       // nhapSoNguyen(), nhapChuoi()

// ===== LOP GIAM KHAO =====
class GiamKhao {
private:
    std::string ma;
    std::string ten;
    double trongSo;

public:
    GiamKhao(std::string m, std::string t, double ts) {
        ma = m;
        ten = t;
        trongSo = ts;
    }

    double getTrongSo() const {
        return trongSo;
    }

    // Hien thi ma va ten giam khao
    void xuat() const {
        std::cout << "Ma giam khao: " << ma << std::endl;
        std::cout << "Ten giam khao: " << ten << std::endl;
    }

    double chamDiem() {
        double diem;

        std::cout << "Giam khao " << ma << " - " << ten
                  << " cham diem (0-10): ";

        while (!(std::cin >> diem) || diem < 0 || diem > 10) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Nhap lai diem (0-10): ";
        }

        return diem;
    }
};

// ===== FACTORY TAO VONG THI =====
class VongThiFactory {
public:
    static std::unique_ptr<VongThi> taoVongThi(int loai) {
        if (loai == 1) {
            return std::make_unique<VongTracNghiem>();
        }

        if (loai == 2) {
            return std::make_unique<VongThucHanh>();
        }

        if (loai == 3) {
            return std::make_unique<VongChungKet>();
        }

        return nullptr;
    }
};

// ===== LOP QUAN LY CUOC THI =====
class GiaiThi {
private:
    std::vector<ThiSinh> ds;

public:
    void dangKy() {
        int n = nhapSoNguyen("Nhap so thi sinh: ", 1, 100);

        for (int i = 0; i < n; i++) {
            std::cout << "\nThi sinh " << i + 1 << std::endl;

            std::string ma = nhapChuoi("Ma thi sinh: ");
            std::string ten = nhapChuoi("Ten thi sinh: ");

            ds.push_back(ThiSinh(ma, ten));
        }
    }

    void nhapDiem(std::vector<GiamKhao>& dsGK,
                  CachTinhDiem& cach,
                  VongThi& vong) {

        std::vector<KetQua> dsKetQua;

        for (int i = 0; i < ds.size(); i++) {
            std::vector<double> dsDiem;

            std::cout << "\nThi sinh: " << ds[i].ten << std::endl;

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
    void xepHang(std::vector<KetQua>& dsKetQua,
                 VongThi& vong) {

        std::sort(dsKetQua.begin(), dsKetQua.end());

        std::cout << "\n===== BANG XEP HANG =====\n";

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

            std::cout << std::fixed << std::setprecision(2);

            std::cout << "\nMa thi sinh: " << dsKetQua[i].ma;
            std::cout << "\nTen thi sinh: " << dsKetQua[i].ten;
            std::cout << "\nHang: " << dsKetQua[i].hang;
            std::cout << "\nDiem: " << dsKetQua[i].diem;

            std::cout << "\nKet qua: "
                      << vong.ketLuan(
                          dsKetQua[i].diem,
                          dsKetQua[i].hang
                      );

            std::cout << "\n-------------------------\n";
        }
    }
};
