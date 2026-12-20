#ifndef GIAMKHAO_GIAITHI_VONGTHI_H
#define GIAMKHAO_GIAITHI_VONGTHI_H

#include <cstddef>   // size_t
#include <map>       // map
#include <memory>    // unique_ptr
#include <string>    // string
#include <vector>    // vector

// ================= Cach tinh diem (Strategy) =================
// LUU Y: file .cpp goc dung cac lop nay nhung khong dinh nghia chung,
// nen duoc khai bao o day de header tu bien dich duoc.
class CachTinhDiem {
public:
    virtual ~CachTinhDiem() = default;
    virtual double tinh(const std::vector<double>& diem) const = 0;
};

// Bo diem cao nhat va thap nhat, lay trung binh phan con lai
class TinhBoCT : public CachTinhDiem {
public:
    double tinh(const std::vector<double>& diem) const override;
};

// Trung binh co trong so theo tung giam khao
class TinhTrongSo : public CachTinhDiem {
private:
    std::vector<double> trongSo;
public:
    explicit TinhTrongSo(std::vector<double> trongSo);
    double tinh(const std::vector<double>& diem) const override;
};

// Tong diem cua tat ca giam khao
class TinhTongDiem : public CachTinhDiem {
public:
    double tinh(const std::vector<double>& diem) const override;
};

// ================= Giam khao =================
class GiamKhao {
private:
    std::string ma;
    std::string ten;
    std::map<std::string, double> bangDiem; // ma thi sinh -> diem da cham
public:
    GiamKhao(const std::string& ma, const std::string& ten);

    const std::string& layMa() const { return ma; }
    const std::string& layTen() const { return ten; }

    void chamDiem(const std::string& maThiSinh, double diem);
    bool daCham(const std::string& maThiSinh) const;
    double layDiem(const std::string& maThiSinh) const;
    void lamMoi(); // Xoa diem de chuan bi cho vong moi
};

// ================= Thi sinh =================
struct ThiSinh {
    std::string ma;
    std::string ten;
    double diem = 0;     // diem cua vong hien tai
    int hang = 0;        // hang trong vong hien tai
    bool diTiep = false;

    // Xep hang: diem cao hon thi "nho hon" (dung truoc) khi sort
    bool operator<(const ThiSinh& other) const { return diem > other.diem; }
};

// ================= Vong thi =================
class VongThi {
private:
    std::string ten;
    std::unique_ptr<CachTinhDiem> cachTinh;
    std::size_t soLuongDiTiep; // so thi sinh toi da di tiep (0 = khong gioi han)
    double diemSan;            // diem toi thieu de di tiep
public:
    VongThi(const std::string& ten, std::unique_ptr<CachTinhDiem> cachTinh,
            std::size_t soLuongDiTiep, double diemSan);

    const std::string& layTen() const { return ten; }

    // Tinh diem, xep hang va xet dieu kien di tiep cho danh sach thi sinh
    void xuLy(std::vector<ThiSinh>& dsThiSinh,
              const std::vector<GiamKhao>& dsGiamKhao) const;
};

// ================= Factory tao vong thi =================
class VongThiFactory {
public:
    // loai: "vongloai", "bankhet", "chungket"
    static std::unique_ptr<VongThi> tao(const std::string& loai);
};

// ================= Giai thi =================
class GiaiThi {
private:
    std::string ten;
    std::vector<ThiSinh> dsThiSinh;
    std::vector<GiamKhao> dsGiamKhao;
    std::vector<std::unique_ptr<VongThi>> dsVongThi;
public:
    explicit GiaiThi(const std::string& ten);

    void themThiSinh(const std::string& ma, const std::string& tenTS);
    void themGiamKhao(const GiamKhao& gk);
    void themVongThi(std::unique_ptr<VongThi> vt);

    GiamKhao& giamKhao(std::size_t i);
    std::size_t soGiamKhao() const { return dsGiamKhao.size(); }
    std::size_t soVongThi() const { return dsVongThi.size(); }
    const std::vector<ThiSinh>& thiSinh() const { return dsThiSinh; }

    // Xu ly mot vong thi: tinh diem, xep hang, loc thi sinh di tiep
    void chayVong(std::size_t viTri);
};

#endif // GIAMKHAO_GIAITHI_VONGTHI_H
