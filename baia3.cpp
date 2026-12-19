#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>

using namespace std;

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
// 2. THI SINH VA CAC LOAI THI SINH
// ======================================================

class ThiSinh {
protected:
    string maTS;
    string tenTS;
    vector<double> diemCacVong;
    bool conThi;

public:
    ThiSinh() {
        conThi = true;
    }

    virtual ~ThiSinh() {}

    virtual string loaiThiSinh() const {
        return "CA NHAN";
    }

    virtual void nhap() {
        maTS = nhapChuoi("Nhap ma: ");
        tenTS = nhapChuoi("Nhap ten: ");
    }

    virtual void xuat() const {
        cout << "Ma thi sinh: " << maTS << endl;
        cout << "Ten thi sinh: " << tenTS << endl;
        cout << "Loai thi sinh: " << loaiThiSinh() << endl;
        cout << "Trang thai: " << (conThi ? "Con thi" : "Bi loai") << endl;
    }

    string layMa() const {
        return maTS;
    }

    string layTen() const {
        return tenTS;
    }

    bool dangConThi() const {
        return conThi;
    }

    void datTrangThai(bool trangThai) {
        conThi = trangThai;
    }

    void themDiem(double diem) {
        diemCacVong.push_back(diem);
    }

    double tongDiem() const {
        double tong = 0;
        size_t i;
        for (i = 0; i < diemCacVong.size(); i++)
            tong += diemCacVong[i];
        return tong;
    }
};

class ThiSinhCaNhan : public ThiSinh {
protected:
    string ngaySinh;
    string gioiTinh;
    string truongHoc;

public:
    string loaiThiSinh() const {
        return "CA NHAN";
    }

    void nhap() {
        cout << "\n--- DANG KY THI SINH CA NHAN ---\n";
        ThiSinh::nhap();
        ngaySinh = nhapChuoi("Nhap ngay sinh: ");
        gioiTinh = nhapChuoi("Nhap gioi tinh: ");
        truongHoc = nhapChuoi("Nhap truong hoc: ");
    }

    void xuat() const {
        ThiSinh::xuat();
        cout << "Ngay sinh: " << ngaySinh << endl;
        cout << "Gioi tinh: " << gioiTinh << endl;
        cout << "Truong hoc: " << truongHoc << endl;
    }
};

class ThiSinhDoi : public ThiSinhCaNhan {
private:
    vector<string> danhSachThanhVien;

public:
    string loaiThiSinh() const {
        return "DOI";
    }

    void nhap() {
        size_t i;
        cout << "\n--- DANG KY THI SINH THEO DOI ---\n";
        ThiSinh::nhap();

        ngaySinh = "Khong ap dung";
        gioiTinh = "Khong ap dung";
        truongHoc = nhapChuoi("Nhap truong/don vi cua doi: ");

        int n = nhapSoNguyen("Nhap so thanh vien trong doi: ", 1);
        danhSachThanhVien.clear();

        for (i = 0; i < (size_t)n; i++) {
            string ten;
            cout << "Nhap ten thanh vien " << i + 1 << ": ";
            ten = nhapChuoi("");
            danhSachThanhVien.push_back(ten);
        }
    }

    void xuat() const {
        ThiSinh::xuat();
        cout << "Truong/don vi: " << truongHoc << endl;
        cout << "Danh sach thanh vien:\n";
        size_t i;
        for (i = 0; i < danhSachThanhVien.size(); i++)
            cout << i + 1 << ". " << danhSachThanhVien[i] << endl;
    }
};

// ======================================================
// 3. CAC PHUONG PHAP TINH DIEM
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
        size_t i;
        for (i = 0; i < diem.size(); i++)
            tong += diem[i];
        return tong;
    }
};

// Bo diem cao nhat va thap nhat neu co tu 3 giam khao
class TinhBoCaoThap : public CachTinhDiem {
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
        size_t i;

        for (i = 0; i < diem.size() && i < trongSo.size(); i++) {
            tong += diem[i] * trongSo[i];
            tongTrongSo += trongSo[i];
        }

        if (tongTrongSo == 0) return 0;
        return tong / tongTrongSo;
    }
};

// ======================================================
// 4. THONG TIN CAC VONG THI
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
        thoiGianLamBai = nhapSoNguyen("Nhap thoi gian bat dau lam bai: ", 1);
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
// 5. GIAM KHAO
// ======================================================

class GiamKhao {
private:
    string ma;
    string ten;
    map<string, double> bangDiem;

public:
    GiamKhao() {}

    GiamKhao(const string& maGK, const string& tenGK) {
        ma = maGK;
        ten = tenGK;
    }

    string layMa() const {
        return ma;
    }

    string layTen() const {
        return ten;
    }

    void chamDiem(const string& maThiSinh, double diem) {
        bangDiem[maThiSinh] = diem;
    }

    bool daCham(const string& maThiSinh) const {
        return bangDiem.find(maThiSinh) != bangDiem.end();
    }

    double layDiem(const string& maThiSinh) const {
        map<string, double>::const_iterator it;
        it = bangDiem.find(maThiSinh);
        if (it == bangDiem.end()) return 0;
        return it->second;
    }

    void lamMoi() {
        bangDiem.clear();
    }
};

// ======================================================
// 6. VONG THI DUNG DE TINH DIEM VA XEP HANG
// ======================================================

class VongThiXetHang {
private:
    string tenVong;
    CachTinhDiem* cachTinh;
    size_t soLuongDiTiep; // 0 = khong gioi han
    double diemSan;

public:
    VongThiXetHang(const string& ten, CachTinhDiem* ct,
                   size_t soLuong, double san) {
        tenVong = ten;
        cachTinh = ct;
        soLuongDiTiep = soLuong;
        diemSan = san;
    }

    ~VongThiXetHang() {
        delete cachTinh;
    }

    string layTen() const {
        return tenVong;
    }

    double tinhDiem(const vector<double>& diem) const {
        return cachTinh->tinh(diem);
    }

    size_t laySoLuongDiTiep() const {
        return soLuongDiTiep;
    }

    double layDiemSan() const {
        return diemSan;
    }
};

// ======================================================
// 7. QUAN LY CUOC THI
// ======================================================

class GiaiThi {
private:
    string tenGiai;
    vector<ThiSinh*> dsThiSinh;
    vector<GiamKhao> dsGiamKhao;
    vector<VongThiXetHang*> dsVongXetHang;
    vector<VongThiCoSo*> dsThongTinVong;

public:
    GiaiThi(const string& ten) {
        tenGiai = ten;
    }

    ~GiaiThi() {
        size_t i;
        for (i = 0; i < dsThiSinh.size(); i++)
            delete dsThiSinh[i];

        for (i = 0; i < dsVongXetHang.size(); i++)
            delete dsVongXetHang[i];

        for (i = 0; i < dsThongTinVong.size(); i++)
            delete dsThongTinVong[i];
    }

    bool trungMaThiSinh(const string& ma) const {
        size_t i;
        for (i = 0; i < dsThiSinh.size(); i++) {
            if (dsThiSinh[i]->layMa() == ma) return true;
        }
        return false;
    }

    void dangKyThiSinh() {
        int chon;
        cout << "\n1. Thi sinh ca nhan\n";
        cout << "2. Thi sinh theo doi\n";
        chon = nhapSoNguyen("Chon loai thi sinh: ", 1);

        if (chon != 1 && chon != 2) {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        ThiSinh* ts;
        if (chon == 1)
            ts = new ThiSinhCaNhan();
        else
            ts = new ThiSinhDoi();

        ts->nhap();

        if (trungMaThiSinh(ts->layMa())) {
            cout << "Ma thi sinh da ton tai. Khong the dang ky!\n";
            delete ts;
            return;
        }

        dsThiSinh.push_back(ts);
        cout << "Dang ky thi sinh thanh cong!\n";
    }

    void hienThiThiSinh() const {
        size_t i;
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh nao.\n";
            return;
        }

        cout << "\n========== DANH SACH THI SINH ==========\n";
        for (i = 0; i < dsThiSinh.size(); i++) {
            cout << "\nThi sinh " << i + 1 << endl;
            dsThiSinh[i]->xuat();
        }
    }

    void themGiamKhao() {
        string ma, ten;
        size_t i;

        ma = nhapChuoi("Nhap ma giam khao: ");
        for (i = 0; i < dsGiamKhao.size(); i++) {
            if (dsGiamKhao[i].layMa() == ma) {
                cout << "Ma giam khao da ton tai!\n";
                return;
            }
        }

        ten = nhapChuoi("Nhap ten giam khao: ");
        dsGiamKhao.push_back(GiamKhao(ma, ten));
        cout << "Them giam khao thanh cong!\n";
    }

    void hienThiGiamKhao() const {
        size_t i;
        if (dsGiamKhao.empty()) {
            cout << "Chua co giam khao.\n";
            return;
        }

        cout << "\n========== DANH SACH GIAM KHAO ==========\n";
        for (i = 0; i < dsGiamKhao.size(); i++) {
            cout << i + 1 << ". " << dsGiamKhao[i].layMa()
                 << " - " << dsGiamKhao[i].layTen() << endl;
        }
    }

    void taoThongTinVong() {
        int chon;
        VongThiCoSo* vong = NULL;

        cout << "\n1. Vong trac nghiem\n";
        cout << "2. Vong thuc hanh\n";
        cout << "3. Vong chung ket\n";
        chon = nhapSoNguyen("Chon loai vong thi: ", 1);

        if (chon == 1)
            vong = new VongTracNghiem();
        else if (chon == 2)
            vong = new VongThucHanh();
        else if (chon == 3)
            vong = new VongChungKet();
        else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        vong->nhap();
        dsThongTinVong.push_back(vong);
        cout << "Da them thong tin vong thi!\n";
    }

    void taoVongXetHang() {
        if (dsThiSinh.empty()) {
            cout << "Can dang ky thi sinh truoc!\n";
            return;
        }
        if (dsGiamKhao.empty()) {
            cout << "Can them giam khao truoc!\n";
            return;
        }

        string ten = nhapChuoi("Nhap ten vong xet hang: ");
        cout << "\n1. Tinh tong diem\n";
        cout << "2. Bo diem cao nhat va thap nhat\n";
        cout << "3. Tinh trung binh co trong so\n";

        int chon = nhapSoNguyen("Chon cach tinh diem: ", 1);
        CachTinhDiem* ct = NULL;

        if (chon == 1) {
            ct = new TinhTongDiem();
        } else if (chon == 2) {
            ct = new TinhBoCaoThap();
        } else if (chon == 3) {
            vector<double> ts;
            size_t i;
            cout << "Nhap trong so theo thu tu giam khao:\n";
            for (i = 0; i < dsGiamKhao.size(); i++) {
                double w = nhapSoThuc(
                    "Trong so cua " + dsGiamKhao[i].layTen() + ": ",
                    0, 10);
                ts.push_back(w);
            }
            ct = new TinhTrongSo(ts);
        } else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        int gioiHan = nhapSoNguyen(
            "So thi sinh toi da duoc di tiep (0 neu khong gioi han): ", 0);
        double diemSan = nhapSoThuc("Nhap diem san: ", 0, 10);

        dsVongXetHang.push_back(
            new VongThiXetHang(ten, ct, (size_t)gioiHan, diemSan));
        cout << "Tao vong xet hang thanh cong!\n";
    }

    void chayVong(size_t viTri) {
        if (viTri >= dsVongXetHang.size()) return;

        VongThiXetHang* vong = dsVongXetHang[viTri];
        size_t i, j;
        vector<ThiSinh*> dsDangThi;

        for (i = 0; i < dsThiSinh.size(); i++) {
            if (dsThiSinh[i]->dangConThi())
                dsDangThi.push_back(dsThiSinh[i]);
        }

        if (dsDangThi.empty()) {
            cout << "Khong con thi sinh nao tham gia!\n";
            return;
        }

        cout << "\n========== NHAP DIEM VONG: "
             << vong->layTen() << " ==========\n";

        for (i = 0; i < dsGiamKhao.size(); i++) {
            cout << "\nGiam khao: " << dsGiamKhao[i].layTen()
                 << " (" << dsGiamKhao[i].layMa() << ")\n";

            for (j = 0; j < dsDangThi.size(); j++) {
                double diem = nhapSoThuc(
                    "Diem cua " + dsDangThi[j]->layTen() + ": ", 0, 10);
                dsGiamKhao[i].chamDiem(dsDangThi[j]->layMa(), diem);
            }
        }

        vector<double> diem;
        vector<double> diemTheoThiSinh;
        for (i = 0; i < dsDangThi.size(); i++) {
            diem.clear();
            for (j = 0; j < dsGiamKhao.size(); j++) {
                if (dsGiamKhao[j].daCham(dsDangThi[i]->layMa()))
                    diem.push_back(dsGiamKhao[j].layDiem(dsDangThi[i]->layMa()));
            }
            diemTheoThiSinh.push_back(vong->tinhDiem(diem));
        }

        // Sap xep chi so theo diem giam dan, khong lam thay doi danh sach goc
        vector<int> thuTu;
        for (i = 0; i < dsDangThi.size(); i++)
            thuTu.push_back((int)i);

        for (i = 0; i < thuTu.size(); i++) {
            for (j = i + 1; j < thuTu.size(); j++) {
                if (diemTheoThiSinh[thuTu[j]] > diemTheoThiSinh[thuTu[i]]) {
                    int temp = thuTu[i];
                    thuTu[i] = thuTu[j];
                    thuTu[j] = temp;
                }
            }
        }

        int hangBien = 0;
        size_t gioiHan = vong->laySoLuongDiTiep();
        if (gioiHan > 0 && gioiHan < thuTu.size()) {
            hangBien = (int)gioiHan;
            double diemTaiBien = diemTheoThiSinh[thuTu[gioiHan - 1]];
            while ((size_t)hangBien < thuTu.size() &&
                   diemTheoThiSinh[thuTu[hangBien]] == diemTaiBien) {
                hangBien++;
            }
        }

        cout << "\n========== KET QUA XEP HANG ==========\n";
        int hang = 0;
        double diemTruoc = -1;
        for (i = 0; i < thuTu.size(); i++) {
            int viTriTS = thuTu[i];
            double d = diemTheoThiSinh[viTriTS];

            if (i == 0 || d != diemTruoc)
                hang = (int)i + 1;

            bool diTiep = (d >= vong->layDiemSan()) &&
                          (hangBien == 0 || (int)i < hangBien);

            dsDangThi[viTriTS]->themDiem(d);
            dsDangThi[viTriTS]->datTrangThai(diTiep);

            cout << "Hang " << hang << ": "
                 << dsDangThi[viTriTS]->layTen()
                 << " (" << dsDangThi[viTriTS]->layMa() << ") - "
                 << fixed << setprecision(2) << d << " diem - "
                 << (diTiep ? "DI TIEP" : "BI LOAI") << endl;

            diemTruoc = d;
        }

        for (i = 0; i < dsGiamKhao.size(); i++)
            dsGiamKhao[i].lamMoi();
    }

    void chayTatCaVong() {
        size_t i;
        if (dsVongXetHang.empty()) {
            cout << "Chua tao vong xet hang nao!\n";
            return;
        }

        for (i = 0; i < dsVongXetHang.size(); i++) {
            cout << "\nBat dau vong " << i + 1 << "...\n";
            chayVong(i);
        }
    }

    void hienThiBangDiem() const {
        size_t i;
        cout << "\n========== TONG KET CUOC THI ==========\n";
        for (i = 0; i < dsThiSinh.size(); i++) {
            cout << "\n";
            dsThiSinh[i]->xuat();
            cout << "Tong diem cac vong: "
                 << fixed << setprecision(2)
                 << dsThiSinh[i]->tongDiem() << endl;
        }
    }

    void hienThiThongTinVong() const {
        size_t i;
        if (dsThongTinVong.empty()) {
            cout << "Chua co thong tin vong thi.\n";
            return;
        }

        for (i = 0; i < dsThongTinVong.size(); i++) {
            cout << "\n--- THONG TIN VONG " << i + 1 << " ---\n";
            dsThongTinVong[i]->xuat();
        }
    }
};

// ======================================================
// 8. HAM MAIN - CHUONG TRINH CHINH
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
                giai.themGiamKhao();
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
