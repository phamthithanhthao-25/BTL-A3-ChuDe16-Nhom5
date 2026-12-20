#include <iostream>    // cout
#include <string>      // string
#include <vector>      // vector
#include <map>         // map
#include <memory>      // unique_ptr, make_unique
#include <algorithm>   // sort, remove_if
#include <stdexcept>   // invalid_argument
#include <utility>     // move
#include <cstddef>     // size_t

using namespace std;
// ================= Giam khao =================
class GiamKhao {
private:
    string ma;
    string ten;
    map<string, double> bangDiem; // ma thi sinh -> diem da cham
public:
    GiamKhao(const string& ma, const string& ten) : ma(ma), ten(ten) {}

    const string& layMa() const { return ma; }
    const string& layTen() const { return ten; }

    void chamDiem(const string& maThiSinh, double diem) {
        if (diem < 0 || diem > 10)
            throw invalid_argument("Diem phai nam trong khoang [0, 10]");
        bangDiem[maThiSinh] = diem;
    }
    bool daCham(const string& maThiSinh) const {
        return bangDiem.count(maThiSinh) > 0;
    }
    double layDiem(const string& maThiSinh) const {
        auto it = bangDiem.find(maThiSinh);
        return it == bangDiem.end() ? 0 : it->second;
    }
    // Xoa diem de chuan bi cho vong moi
    void lamMoi() { bangDiem.clear(); }
};

// ================= Thi sinh =================
struct ThiSinh {
    string ma;
    string ten;
    double diem = 0;   // diem cua vong hien tai
    int hang = 0;      // hang trong vong hien tai
    bool diTiep = false;

    // Xep hang: diem cao hon thi "nho hon" (dung truoc) khi sort
    bool operator<(const ThiSinh& other) const {
        return diem > other.diem;
    }
};

// ================= Vong thi =================
class VongThi {
private:
    string ten;
    unique_ptr<CachTinhDiem> cachTinh;
    size_t soLuongDiTiep; // so thi sinh toi da di tiep (0 = khong gioi han)
    double diemSan;       // diem toi thieu de di tiep
public:
    VongThi(const string& ten, unique_ptr<CachTinhDiem> cachTinh,
            size_t soLuongDiTiep, double diemSan)
        : ten(ten), cachTinh(move(cachTinh)),
          soLuongDiTiep(soLuongDiTiep), diemSan(diemSan) {}

    const string& layTen() const { return ten; }

    // Tinh diem, xep hang va xet dieu kien di tiep cho danh sach thi sinh
    void xuLy(vector<ThiSinh>& dsThiSinh, const vector<GiamKhao>& dsGiamKhao) const {
        // 1. Tinh diem cho tung thi sinh
        for (auto& ts : dsThiSinh) {
            vector<double> diem;
            for (const auto& gk : dsGiamKhao) {
                if (gk.daCham(ts.ma)) diem.push_back(gk.layDiem(ts.ma));
            }
            ts.diem = cachTinh->tinh(diem);
        }
        // 2. Xep hang: diem giam dan (dung operator<), dong diem cung hang
        sort(dsThiSinh.begin(), dsThiSinh.end());
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            if (i > 0 && dsThiSinh[i].diem == dsThiSinh[i - 1].diem)
                dsThiSinh[i].hang = dsThiSinh[i - 1].hang;
            else
                dsThiSinh[i].hang = static_cast<int>(i) + 1;
        }
        // 3. Xet dieu kien di tiep: dat diem san va nam trong top (ke ca dong hang)
        int hangBien = 0;
        if (soLuongDiTiep > 0 && soLuongDiTiep < dsThiSinh.size())
            hangBien = dsThiSinh[soLuongDiTiep - 1].hang;
        for (auto& ts : dsThiSinh) {
            bool datDiem = ts.diem >= diemSan;
            bool trongTop = (hangBien == 0) || (ts.hang <= hangBien);
            ts.diTiep = datDiem && trongTop;
        }
    }
};

// ================= Factory tao vong thi =================
class VongThiFactory {
public:
    // loai: "vongloai", "bankhet", "chungket"
    static unique_ptr<VongThi> tao(const string& loai) {
        if (loai == "vongloai")
            return make_unique<VongThi>("Vong loai", make_unique<TinhBoCT>(), 10, 5.0);
        if (loai == "bankhet")
            return make_unique<VongThi>("Ban ket",
                                        make_unique<TinhTrongSo>(vector<double>{1, 1, 2, 2}),
                                        5, 6.0);
        if (loai == "chungket")
            return make_unique<VongThi>("Chung ket", make_unique<TinhTongDiem>(), 3, 0.0);
        throw invalid_argument("Loai vong thi khong hop le: " + loai);
    }
};

// ================= Giai thi =================
class GiaiThi {
private:
    string ten;
    vector<ThiSinh> dsThiSinh;
    vector<GiamKhao> dsGiamKhao;
    vector<unique_ptr<VongThi>> dsVongThi;
public:
    explicit GiaiThi(const string& ten) : ten(ten) {}

    void themThiSinh(const string& ma, const string& tenTS) {
        ThiSinh ts;
        ts.ma = ma;
        ts.ten = tenTS;
        dsThiSinh.push_back(ts);
    }
    void themGiamKhao(const GiamKhao& gk) { dsGiamKhao.push_back(gk); }
    void themVongThi(unique_ptr<VongThi> vt) { dsVongThi.push_back(move(vt)); }

    GiamKhao& giamKhao(size_t i) { return dsGiamKhao.at(i); }
    size_t soGiamKhao() const { return dsGiamKhao.size(); }
    size_t soVongThi() const { return dsVongThi.size(); }
    const vector<ThiSinh>& thiSinh() const { return dsThiSinh; }

    // Xu ly mot vong thi: tinh diem, xep hang, loc thi sinh di tiep
    void chayVong(size_t viTri) {
        const VongThi& vong = *dsVongThi.at(viTri);
        vong.xuLy(dsThiSinh, dsGiamKhao);

        cout << "=== " << ten << " - " << vong.layTen() << " ===\n";
        for (const auto& ts : dsThiSinh) {
            cout << "Hang " << ts.hang << ": " << ts.ten << " (" << ts.ma << ") - "
                 << ts.diem << " diem - " << (ts.diTiep ? "DI TIEP" : "bi loai") << "\n";
        }
        // Giu lai thi sinh di tiep, chuan bi cho vong sau
        dsThiSinh.erase(remove_if(dsThiSinh.begin(), dsThiSinh.end(),
                                  [](const ThiSinh& t) { return !t.diTiep; }),
                        dsThiSinh.end());
        for (auto& gk : dsGiamKhao) gk.lamMoi();
    }
};
