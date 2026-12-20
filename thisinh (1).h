#ifndef THISINH_H
#define THISINH_H

#include <string>
#include <vector>

// Cac ham nhap du lieu (dinh nghia trong file chinh baiA3.cpp)
std::string nhapChuoi(std::string thongBao);
int nhapSoNguyen(std::string thongBao, int min, int max);

// ==================== LOP THI SINH ====================

class ThiSinh {
public:
    std::string maTS, tenTS;
    std::vector<double> diemCacVong;
    bool conThi;

    ThiSinh();
    virtual ~ThiSinh();

    virtual void nhap();
    virtual void xuat() const;

    double tongDiem() const;
    bool operator<(const ThiSinh& other) const;
};

// ==================== THI SINH CA NHAN ====================

class ThiSinhCaNhan : public ThiSinh {
protected:
    std::string ngaySinh, gioiTinh, truongHoc;

    virtual std::string tenLoai() const;

public:
    void nhap();
    void xuat() const;
};

// ==================== THI SINH DOI ====================

class ThiSinhDoi : public ThiSinhCaNhan {
private:
    std::vector<std::string> danhSachThanhVien;

protected:
    std::string tenLoai() const override;

public:
    void nhap();
    void xuat() const;
};

#endif
