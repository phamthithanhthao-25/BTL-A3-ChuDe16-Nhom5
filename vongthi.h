#ifndef VONGTHI_H
#define VONGTHI_H

#include <string>
#include <vector>
#include "cachtinhdiem.h"

// Khai bao cac ham nhap du lieu dung chung (dinh nghia o QuanLyCuocThi)
std::string nhapChuoi(std::string thongBao);
int nhapSoNguyen(std::string thongBao, int min, int max);
double nhapSoThuc(std::string thongBao, double min, double max);

// ==================== LOP VONG THI ====================

class VongThi {
protected:
    std::string maVong, tenVong;
    int thoiGian;
    double diemToiDa;
    double diemDat;

private:
    // Cam copy de tranh ro ri bo nho
    VongThi(const VongThi&);
    VongThi& operator=(const VongThi&);

public:
    VongThi();
    virtual ~VongThi() {}

    virtual std::string loaiVong() const = 0;

    // Goi y them khi giam khao nhap diem (vd: vong trac nghiem nhap so cau dung)
    virtual std::string goiYNhap() const;

    // Doi gia tri giam khao nhap thanh diem hop le, tra ve -1 neu khong hop le
    virtual double quyDoiDiem(double diemNhap) const;

    virtual void nhap();
    virtual void xuat() const;

    // Ham ao cham diem: tong hop diem cac giam khao theo cach tinh da chon
    virtual double ChamDiem(const std::vector<double>& diem,
                            CachTinhDiem& cach) const;

    // Ham ao dieu kien di tiep
    virtual bool DieuKienDi(double diem, int hang) const;

    virtual std::string ketLuan(double diem, int hang) const;

    std::string getTen() const;
};

class VongTracNghiem : public VongThi {
private:
    int soCauHoi;
    int thoiGianLamBai;
    double diemMoiCau;

public:
    VongTracNghiem();

    std::string loaiVong() const override;
    std::string goiYNhap() const override;

    void nhap() override;
    void xuat() const override;

    double quyDoiDiem(double soCauDung) const override;
    bool DieuKienDi(double diem, int hang) const override;
};

class VongThucHanh : public VongTracNghiem {
private:
    std::string tenBai;
    std::string yeuCau;
    int thoiGianLamBai;

public:
    VongThucHanh();

    std::string loaiVong() const override;
    std::string goiYNhap() const override;
    double quyDoiDiem(double diemNhap) const override;

    void nhap() override;
    void xuat() const override;

    bool DieuKienDi(double diem, int hang) const override;
};

class VongChungKet : public VongThucHanh {
private:
    std::string hinhThuc;
    int soGiamKhao;
    std::string tieuChi;

public:
    VongChungKet();

    std::string loaiVong() const override;

    void nhap() override;
    void xuat() const override;

    bool DieuKienDi(double diem, int hang) const override;
    std::string ketLuan(double diem, int hang) const override;
};

// ==================== FACTORY TAO VONG THI ====================

class VongThiFactory {
public:
    // Tra ve con tro moi , NULL neu loai sai
    static VongThi* taoVongThi(int loai);
};

#endif