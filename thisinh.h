#ifndef THISINH_H
#define THISINH_H

#include <string>
#include <vector>

// Cac ham nhap du lieu (dinh nghia trong baia3.cpp)
std::string nhapChuoi(std::string thongBao);
int nhapSoNguyen(std::string thongBao, int minValue);

// ======================================================
// THI SINH VA CAC LOAI THI SINH
// ======================================================

class ThiSinh {
protected:
    std::string maTS;
    std::string tenTS;
    std::vector<double> diemCacVong;
    bool conThi;

public:
    ThiSinh();
    virtual ~ThiSinh();

    virtual std::string loaiThiSinh() const;
    virtual void nhap();
    virtual void xuat() const;

    std::string layMa() const;
    std::string layTen() const;
    bool dangConThi() const;
    void datTrangThai(bool trangThai);
    void themDiem(double diem);
    double tongDiem() const;
};

class ThiSinhCaNhan : public ThiSinh {
protected:
    std::string ngaySinh;
    std::string gioiTinh;
    std::string truongHoc;

public:
    std::string loaiThiSinh() const;
    void nhap();
    void xuat() const;
};

class ThiSinhDoi : public ThiSinhCaNhan {
private:
    std::vector<std::string> danhSachThanhVien;

public:
    std::string loaiThiSinh() const;
    void nhap();
    void xuat() const;
};

#endif
