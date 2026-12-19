#ifndef QUANLYVONGTHI_H
#define QUANLYVONGTHI_H

#include <string>
#include <vector>
#include <memory>

// Cac ham ho tro nhap du lieu
std::string nhapChuoi(std::string tb);
int nhapSoNguyen(std::string tb, int min);
double nhapSoThuc(std::string tb, double min, double max);

// Lop co so truu tuong
class VongThiCoSo {
protected:
    std::string maVong;
    std::string tenVong;
    int thoiGian;
    double diemToiDa;

public:
    VongThiCoSo();
    virtual ~VongThiCoSo() {}

    virtual std::string loaiVong() const = 0;
    virtual void nhap();
    virtual void xuat() const;
    double layDiemToiDa() const;
};

// Lop ke thua: Vong trac nghiem
class VongTracNghiem : public VongThiCoSo {
private:
    int soCauHoi;
    double diemMoiCau;

public:
    std::string loaiVong() const override;
    void nhap() override;
    void xuat() const override;
};

// Lop ke thua: Vong thuc hanh
class VongThucHanh : public VongThiCoSo {
private:
    std::string tenBaiThucHanh;
    std::string yeuCauBaiThi;
    int thoiGianLamBai;

public:
    std::string loaiVong() const override;
    void nhap() override;
    void xuat() const override;
};

// Lop ke thua: Vong chung ket
class VongChungKet : public VongThiCoSo {
private:
    std::string hinhThucThi;
    int soGiamKhao;
    std::string tieuChiDanhGia;

public:
    std::string loaiVong() const override;
    void nhap() override;
    void xuat() const override;
};

// Lop quan ly danh sach vong thi
class QuanLyVongThi {
private:
    std::vector<std::unique_ptr<VongThiCoSo>> dsVongThi;

public:
    void themVong(std::unique_ptr<VongThiCoSo> vong);
    void nhapDanhSach();
    void xuatDanhSach() const;
};

#endif
