// Bien dich: g++ -std=c++14 baia3.cpp -o baia3
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
#include <memory>
#include <stdexcept>

using namespace std;

// ======================================================
// 1. CAC HAM NHAP DU LIEU
// ======================================================

void xoaBoDem() {
    cin.clear();
    cin.ignore();
}

int nhapSoNguyen(string thongBao, int minValue) {
    int x;
    while (true) {
        cout << thongBao;
        if (cin >> x && x >= minValue) {
            xoaBoDem();
            return x;
        }
        cout << "Du lieu khong hop le. Vui long nhap lai!\n";
        xoaBoDem();
    }
}

double nhapSoThuc(string thongBao, double minValue, double maxValue) {
    double x;
    while (true) {
        cout << thongBao;
        if (cin >> x && x >= minValue && x <= maxValue) {
            xoaBoDem();
            return x;
        }
        cout << "Diem phai nam trong khoang [" << minValue
             << ", " << maxValue << "]. Nhap lai!\n";
        xoaBoDem();
    }
}

string nhapChuoi(string thongBao) {
    string s;
    do {
        cout << thongBao;
        getline(cin, s);
        if (s.empty()) cout << "Khong duoc de trong. Nhap lai!\n";
    } while (s.empty());
    return s;
}

// ======================================================
// 2. CAC PHUONG PHAP TINH DIEM
// ======================================================

class CachTinhDiem {
public:
    virtual double tinh(const vector<double>& diem) const = 0;
    virtual ~CachTinhDiem() {}
};

// Tinh tong diem cua tat ca giam khao
class TinhTongDiem : public CachTinhDiem {
public:
    double tinh(const vector<double>& diem) const {
        double tong = 0;
        for (size_t i = 0; i < diem.size(); i++)
            tong += diem[i];
        return tong;
    }
};

// Bo diem cao nhat va thap nhat neu co tu 3 giam khao
class TinhBoCT : public CachTinhDiem {
public:
    double tinh(const vector<double>& diem) const {
        if (diem.empty()) return 0;

        vector<double> ds = diem;
        sort(ds.begin(), ds.end());

        double tong = 0;
        size_t i;

        if (ds.size() >= 3) {
            for (i = 1; i < ds.size() - 1; i++)
                tong += ds[i];
            return tong / (ds.size() - 2);
        }

        for (i = 0; i < ds.size(); i++)
            tong += ds[i];

        return tong / ds.size();
    }
};

// Tinh diem trung binh co trong so
class TinhTrongSo : public CachTinhDiem {
private:
    vector<double> trongSo;

public:
    TinhTrongSo(const vector<double>& ts) {
        trongSo = ts;
    }

    double tinh(const vector<double>& diem) const {
        double tong = 0;
        double tongTrongSo = 0;

        for (size_t i = 0; i < diem.size() && i < trongSo.size(); i++) {
            tong += diem[i] * trongSo[i];
            tongTrongSo += trongSo[i];
        }

        if (tongTrongSo == 0) return 0;
        return tong / tongTrongSo;
    }
};

// ======================================================
// 3. THONG TIN CAC VONG THI (mo ta vong thi)
// ======================================================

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

class VongTracNghiem : public VongThiCoSo {
private:
    int soCauHoi;
    double diemMoiCau;

public:
    string loaiVong() const {
        return "VONG TRAC NGHIEM";
    }

    void nhap() {
        VongThiCoSo::nhap();
        soCauHoi = nhapSoNguyen("Nhap so cau hoi: ", 1);
        diemMoiCau = nhapSoThuc("Nhap diem moi cau: ", 0.01, 10);
    }

    void xuat() const {
        VongThiCoSo::xuat();
        cout << "So cau hoi: " << soCauHoi << endl;
        cout << "Diem moi cau: " << diemMoiCau << endl;
    }
};

class VongThucHanh : public VongThiCoSo {
private:
    string tenBaiThucHanh;
    string yeuCauBaiThi;
    int thoiGianLamBai;

public:
    string loaiVong() const {
        return "VONG THUC HANH";
    }

    void nhap() {
        VongThiCoSo::nhap();
        tenBaiThucHanh = nhapChuoi("Nhap ten bai thuc hanh: ");
        thoiGianLamBai = nhapSoNguyen("Nhap thoi gian lam bai (phut): ", 1);
        yeuCauBaiThi = nhapChuoi("Nhap yeu cau bai thi: ");
    }

    void xuat() const {
        VongThiCoSo::xuat();
        cout << "Ten bai thuc hanh: " << tenBaiThucHanh << endl;
        cout << "Thoi gian lam bai: " << thoiGianLamBai << " phut\n";
        cout << "Yeu cau: " << yeuCauBaiThi << endl;
    }
};

class VongChungKet : public VongThiCoSo {
private:
    string hinhThucThi;
    int soGiamKhao;
    string tieuChiDanhGia;

public:
    string loaiVong() const {
        return "VONG CHUNG KET";
    }

    void nhap() {
        VongThiCoSo::nhap();
        hinhThucThi = nhapChuoi("Nhap hinh thuc thi: ");
        soGiamKhao = nhapSoNguyen("Nhap so giam khao: ", 1);
        tieuChiDanhGia = nhapChuoi("Nhap tieu chi danh gia: ");
    }

    void xuat() const {
        VongThiCoSo::xuat();
        cout << "Hinh thuc thi: " << hinhThucThi << endl;
        cout << "So giam khao: " << soGiamKhao << endl;
        cout << "Tieu chi: " << tieuChiDanhGia << endl;
    }
};

// ======================================================
// 4. GIAM KHAO
// ======================================================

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

// ======================================================
// 5. THI SINH
// ======================================================

struct ThiSinh {
    string ma;
    string ten;
    string loai = "CA NHAN"; // "CA NHAN" hoac "DOI"
    string chiTiet;          // thong tin them (ngay sinh, thanh vien, ...)
    double diem = 0;         // diem cua vong hien tai
    double tongDiem = 0;     // tong diem cac vong da thi
    int hang = 0;            // hang trong vong hien tai
    bool diTiep = false;

    // Xep hang: diem cao hon thi "nho hon" (dung truoc) khi sort
    bool operator<(const ThiSinh& other) const {
        return diem > other.diem;
    }
};

// ======================================================
// 6. VONG THI (TINH DIEM, XEP HANG, XET DI TIEP)
// ======================================================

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

// ======================================================
// 7. FACTORY TAO VONG THI
// ======================================================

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

// ======================================================
// 8. QUAN LY CUOC THI
// ======================================================

class GiaiThi {
private:
    string ten;
    vector<ThiSinh> dsThiSinh;                    // thi sinh dang con thi
    vector<ThiSinh> dsBiLoai;                     // thi sinh da bi loai
    vector<GiamKhao> dsGiamKhao;
    vector<unique_ptr<VongThi>> dsVongThi;        // vong tinh diem, xep hang
    vector<unique_ptr<VongThiCoSo>> dsThongTinVong; // mo ta cac vong thi

    // Nhap diem cua tung giam khao cho tung thi sinh dang thi
    void nhapDiemVong(const VongThi& vong) {
        cout << "\n========== NHAP DIEM VONG: " << vong.layTen() << " ==========\n";
        for (auto& gk : dsGiamKhao) {
            cout << "\nGiam khao: " << gk.layTen() << " (" << gk.layMa() << ")\n";
            for (const auto& ts : dsThiSinh) {
                double diem = nhapSoThuc("Diem cua " + ts.ten + ": ", 0, 10);
                gk.chamDiem(ts.ma, diem);
            }
        }
    }

    // Tao chuoi thong tin chi tiet cua thi sinh theo loai
    static void inChiTiet(const ThiSinh& ts) {
        cout << "Ma thi sinh: " << ts.ma << endl;
        cout << "Ten thi sinh: " << ts.ten << endl;
        cout << "Loai thi sinh: " << ts.loai << endl;
        cout << ts.chiTiet;
    }

    bool trungMaThiSinh(const string& ma) const {
        for (const auto& ts : dsThiSinh)
            if (ts.ma == ma) return true;
        for (const auto& ts : dsBiLoai)
            if (ts.ma == ma) return true;
        return false;
    }

public:
    explicit GiaiThi(const string& ten) : ten(ten) {}

    // ---- Cac ham co ban ----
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

    // ---- Dang ky thi sinh (nhap tu ban phim) ----
    void dangKyThiSinh() {
        cout << "\n1. Thi sinh ca nhan\n";
        cout << "2. Thi sinh theo doi\n";
        int chon = nhapSoNguyen("Chon loai thi sinh: ", 1);

        if (chon != 1 && chon != 2) {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        ThiSinh ts;
        if (chon == 1) {
            cout << "\n--- DANG KY THI SINH CA NHAN ---\n";
            ts.loai = "CA NHAN";
        } else {
            cout << "\n--- DANG KY THI SINH THEO DOI ---\n";
            ts.loai = "DOI";
        }

        ts.ma = nhapChuoi("Nhap ma thi sinh: ");
        if (trungMaThiSinh(ts.ma)) {
            cout << "Ma thi sinh da ton tai. Khong the dang ky!\n";
            return;
        }
        ts.ten = nhapChuoi("Nhap ten thi sinh: ");

        if (chon == 1) {
            string ngaySinh = nhapChuoi("Nhap ngay sinh: ");
            string gioiTinh = nhapChuoi("Nhap gioi tinh: ");
            string truong = nhapChuoi("Nhap truong hoc: ");
            ts.chiTiet = "Ngay sinh: " + ngaySinh + "\n" +
                         "Gioi tinh: " + gioiTinh + "\n" +
                         "Truong hoc: " + truong + "\n";
        } else {
            string truong = nhapChuoi("Nhap truong/don vi cua doi: ");
            int n = nhapSoNguyen("Nhap so thanh vien trong doi: ", 1);
            ts.chiTiet = "Truong/don vi: " + truong + "\nDanh sach thanh vien:\n";
            for (int i = 0; i < n; i++) {
                string tv = nhapChuoi("Nhap ten thanh vien " + to_string(i + 1) + ": ");
                ts.chiTiet += to_string(i + 1) + ". " + tv + "\n";
            }
        }

        dsThiSinh.push_back(ts);
        cout << "Dang ky thi sinh thanh cong!\n";
    }

    void hienThiThiSinh() const {
        if (dsThiSinh.empty() && dsBiLoai.empty()) {
            cout << "Chua co thi sinh nao.\n";
            return;
        }

        cout << "\n========== DANH SACH THI SINH ==========\n";
        int stt = 1;
        for (const auto& ts : dsThiSinh) {
            cout << "\nThi sinh " << stt++ << endl;
            inChiTiet(ts);
            cout << "Trang thai: Con thi\n";
        }
        for (const auto& ts : dsBiLoai) {
            cout << "\nThi sinh " << stt++ << endl;
            inChiTiet(ts);
            cout << "Trang thai: Bi loai\n";
        }
    }

    // ---- Giam khao ----
    void themGiamKhaoTuBanPhim() {
        string ma = nhapChuoi("Nhap ma giam khao: ");
        for (const auto& gk : dsGiamKhao) {
            if (gk.layMa() == ma) {
                cout << "Ma giam khao da ton tai!\n";
                return;
            }
        }

        string tenGK = nhapChuoi("Nhap ten giam khao: ");
        dsGiamKhao.push_back(GiamKhao(ma, tenGK));
        cout << "Them giam khao thanh cong!\n";
    }

    void hienThiGiamKhao() const {
        if (dsGiamKhao.empty()) {
            cout << "Chua co giam khao.\n";
            return;
        }

        cout << "\n========== DANH SACH GIAM KHAO ==========\n";
        for (size_t i = 0; i < dsGiamKhao.size(); i++) {
            cout << i + 1 << ". " << dsGiamKhao[i].layMa()
                 << " - " << dsGiamKhao[i].layTen() << endl;
        }
    }

    // ---- Thong tin (mo ta) cac vong thi ----
    void taoThongTinVong() {
        cout << "\n1. Vong trac nghiem\n";
        cout << "2. Vong thuc hanh\n";
        cout << "3. Vong chung ket\n";
        int chon = nhapSoNguyen("Chon loai vong thi: ", 1);

        unique_ptr<VongThiCoSo> vong;
        if (chon == 1)
            vong.reset(new VongTracNghiem());
        else if (chon == 2)
            vong.reset(new VongThucHanh());
        else if (chon == 3)
            vong.reset(new VongChungKet());
        else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        vong->nhap();
        dsThongTinVong.push_back(move(vong));
        cout << "Da them thong tin vong thi!\n";
    }

    void hienThiThongTinVong() const {
        if (dsThongTinVong.empty()) {
            cout << "Chua co thong tin vong thi.\n";
            return;
        }

        for (size_t i = 0; i < dsThongTinVong.size(); i++) {
            cout << "\n--- THONG TIN VONG " << i + 1 << " ---\n";
            dsThongTinVong[i]->xuat();
        }
    }

    // ---- Tao vong tinh diem va xep hang ----
    void taoVongXetHang() {
        if (dsThiSinh.empty()) {
            cout << "Can dang ky thi sinh truoc!\n";
            return;
        }
        if (dsGiamKhao.empty()) {
            cout << "Can them giam khao truoc!\n";
            return;
        }

        cout << "\n1. Tao vong tuy chinh\n";
        cout << "2. Vong loai (mau)\n";
        cout << "3. Ban ket (mau, trong so 1-1-2-2 cho 4 giam khao)\n";
        cout << "4. Chung ket (mau)\n";
        int loai = nhapSoNguyen("Chon: ", 1);

        if (loai >= 2 && loai <= 4) {
            const char* tenLoai[] = {"vongloai", "bankhet", "chungket"};
            try {
                dsVongThi.push_back(VongThiFactory::tao(tenLoai[loai - 2]));
                cout << "Tao vong thi mau thanh cong!\n";
            } catch (const exception& e) {
                cout << "Loi: " << e.what() << endl;
            }
            return;
        }
        if (loai != 1) {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        string tenVong = nhapChuoi("Nhap ten vong xet hang: ");
        cout << "\n1. Tinh tong diem\n";
        cout << "2. Bo diem cao nhat va thap nhat\n";
        cout << "3. Tinh trung binh co trong so\n";

        int chon = nhapSoNguyen("Chon cach tinh diem: ", 1);
        unique_ptr<CachTinhDiem> ct;

        if (chon == 1) {
            ct = make_unique<TinhTongDiem>();
        } else if (chon == 2) {
            ct = make_unique<TinhBoCT>();
        } else if (chon == 3) {
            vector<double> ts;
            cout << "Nhap trong so theo thu tu giam khao:\n";
            for (size_t i = 0; i < dsGiamKhao.size(); i++) {
                double w = nhapSoThuc(
                    "Trong so cua " + dsGiamKhao[i].layTen() + ": ", 0, 10);
                ts.push_back(w);
            }
            ct = make_unique<TinhTrongSo>(ts);
        } else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        int gioiHan = nhapSoNguyen(
            "So thi sinh toi da duoc di tiep (0 neu khong gioi han): ", 0);
        double diemSan = nhapSoThuc("Nhap diem san: ", 0, 10);

        dsVongThi.push_back(
            make_unique<VongThi>(tenVong, move(ct), (size_t)gioiHan, diemSan));
        cout << "Tao vong xet hang thanh cong!\n";
    }

    // ---- Xu ly mot vong thi: nhap diem, tinh diem, xep hang, loc thi sinh ----
    void chayVong(size_t viTri) {
        const VongThi& vong = *dsVongThi.at(viTri);

        if (dsThiSinh.empty()) {
            cout << "Khong con thi sinh nao tham gia!\n";
            return;
        }

        nhapDiemVong(vong);
        vong.xuLy(dsThiSinh, dsGiamKhao);

        cout << "\n========== " << ten << " - " << vong.layTen() << " ==========\n";
        for (auto& ts : dsThiSinh) {
            ts.tongDiem += ts.diem;
            cout << "Hang " << ts.hang << ": " << ts.ten << " (" << ts.ma << ") - "
                 << fixed << setprecision(2) << ts.diem << " diem - "
                 << (ts.diTiep ? "DI TIEP" : "BI LOAI") << "\n";
        }

        // Giu lai thi sinh di tiep, chuyen thi sinh bi loai sang danh sach rieng
        vector<ThiSinh> conLai;
        for (const auto& ts : dsThiSinh) {
            if (ts.diTiep) conLai.push_back(ts);
            else dsBiLoai.push_back(ts);
        }
        dsThiSinh.swap(conLai);

        for (auto& gk : dsGiamKhao) gk.lamMoi();
    }

    void chayTatCaVong() {
        if (dsVongThi.empty()) {
            cout << "Chua tao vong xet hang nao!\n";
            return;
        }

        for (size_t i = 0; i < dsVongThi.size(); i++) {
            cout << "\nBat dau vong " << i + 1 << "...\n";
            chayVong(i);
        }
    }

    void hienThiBangDiem() const {
        cout << "\n========== TONG KET CUOC THI ==========\n";
        if (dsThiSinh.empty() && dsBiLoai.empty()) {
            cout << "Chua co thi sinh nao.\n";
            return;
        }
        for (const auto& ts : dsThiSinh) {
            cout << "\n";
            inChiTiet(ts);
            cout << "Trang thai: Con thi\n";
            cout << "Tong diem cac vong: " << fixed << setprecision(2) << ts.tongDiem << endl;
        }
        for (const auto& ts : dsBiLoai) {
            cout << "\n";
            inChiTiet(ts);
            cout << "Trang thai: Bi loai\n";
            cout << "Tong diem cac vong: " << fixed << setprecision(2) << ts.tongDiem << endl;
        }
    }
};

// ======================================================
// 9. HAM MAIN - CHUONG TRINH CHINH
// ======================================================

int main() {
    GiaiThi giai("CUOC THI TAI NANG");

    int chon;
    do {
        cout << "\n\n============================================\n";
        cout << "          CHUONG TRINH QUAN LY CUOC THI\n";
        cout << "============================================\n";
        cout << "1. Dang ky thi sinh\n";
        cout << "2. Hien thi danh sach thi sinh\n";
        cout << "3. Them giam khao\n";
        cout << "4. Hien thi danh sach giam khao\n";
        cout << "5. Them thong tin vong thi\n";
        cout << "6. Hien thi thong tin cac vong thi\n";
        cout << "7. Tao vong tinh diem va xep hang\n";
        cout << "8. Chay tat ca cac vong thi\n";
        cout << "9. Xem tong ket diem thi sinh\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "============================================\n";

        chon = nhapSoNguyen("Nhap lua chon: ", 0);

        switch (chon) {
            case 1:
                giai.dangKyThiSinh();
                break;
            case 2:
                giai.hienThiThiSinh();
                break;
            case 3:
                giai.themGiamKhaoTuBanPhim();
                break;
            case 4:
                giai.hienThiGiamKhao();
                break;
            case 5:
                giai.taoThongTinVong();
                break;
            case 6:
                giai.hienThiThongTinVong();
                break;
            case 7:
                giai.taoVongXetHang();
                break;
            case 8:
                giai.chayTatCaVong();
                break;
            case 9:
                giai.hienThiBangDiem();
                break;
            case 0:
                cout << "Da thoat chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
