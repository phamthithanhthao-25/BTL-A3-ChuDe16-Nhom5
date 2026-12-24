#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <cstddef>
#include <cstdlib>

using namespace std;

// ==================== HAM NHAP DU LIEU (tu QuanLyCuocThi) ====================

string nhapChuoi(string thongBao) {
    string s;
    cout << thongBao;
    getline(cin >> ws, s);
    return s;
}

int nhapSoNguyen(string thongBao, int min, int max) {
    int x;
    cout << thongBao;

    while (!(cin >> x) || x < min || x > max) {
        if (cin.eof()) exit(0);   // het du lieu nhap -> tranh lap vo han
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhap lai: ";
    }
    return x;
}

double nhapSoThuc(string thongBao, double min, double max) {
    double x;
    cout << thongBao;

    while (!(cin >> x) || x < min || x > max) {
        if (cin.eof()) exit(0);   // het du lieu nhap -> tranh lap vo han
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhap lai: ";
    }
    return x;
}

// ==================== LOP THI SINH ====================

class ThiSinh {
public:
    string maTS, tenTS;
    vector<double> diemCacVong;
    bool conThi;

    ThiSinh() : conThi(true) {}
    virtual ~ThiSinh() {}

    virtual void nhap() {
        maTS = nhapChuoi("Nhap ma : ");
        tenTS = nhapChuoi("Nhap ten : ");
    }

    virtual void xuat() const {
        cout << "Ma thi sinh: " << maTS << '\n';
        cout << "Ten thi sinh: " << tenTS << '\n';
        cout << "Tong diem: " << fixed << setprecision(2) << tongDiem() << '\n';
        cout << "Trang thai: " << (conThi ? "Con thi" : "Bi loai") << '\n';
    }

    double tongDiem() const {
        double tong = 0;
        for (size_t i = 0; i < diemCacVong.size(); ++i) {
            tong += diemCacVong[i];
        }
        return tong;
    }
    
    bool operator<(const ThiSinh& other) const {
        return tongDiem() > other.tongDiem();
    }

};

class ThiSinhCaNhan : public ThiSinh {
protected:
    string ngaySinh, gioiTinh, truongHoc;

    virtual string tenLoai() const {
        return "Ca nhan";
    }

public:
    void nhap() {
        cout << "\n--- DANG KY THI SINH CA NHAN ---\n";
        ThiSinh::nhap();

        ngaySinh = nhapChuoi("Nhap ngay sinh: ");
        gioiTinh = nhapChuoi("Nhap gioi tinh: ");
        truongHoc = nhapChuoi("Nhap truong hoc: ");
    }

    void xuat() const {
        cout << "\nLoai thi sinh: " << tenLoai() << '\n';
        ThiSinh::xuat();
        cout << "Ngay sinh: " << ngaySinh << '\n';
        cout << "Gioi tinh: " << gioiTinh << '\n';
        cout << "Truong hoc: " << truongHoc << '\n';
    }
};

class ThiSinhDoi : public ThiSinhCaNhan {
private:
    vector<string> danhSachThanhVien;

protected:
    string tenLoai() const override {
        return "Thi sinh doi";
    }

public:
    void nhap() {
        cout << "\n--- DANG KY THI SINH DOI ---\n";
        ThiSinh::nhap();

        int n = nhapSoNguyen("Nhap so luong thanh vien (lon hon 0): ", 1, 100);
        danhSachThanhVien.clear();

        for (int i = 0; i < n; ++i) {
            cout << "Thanh vien " << i + 1 << " - ";
            string ten = nhapChuoi("Nhap ten: ");
            danhSachThanhVien.push_back(ten);
        }
    }

    void xuat() const {
        cout << "\nLoai thi sinh: " << tenLoai() << '\n';
        ThiSinh::xuat();
        cout << "Danh sach thanh vien:\n";
        for (size_t i = 0; i < danhSachThanhVien.size(); ++i)
            cout << i + 1 << ". " << danhSachThanhVien[i] << '\n';
    }
};

// ==================== CAC CACH TINH DIEM  ====================

class CachTinhDiem {
public:
    virtual double tinh(const vector<double>& diem) const = 0;
    virtual ~CachTinhDiem() {}
};

// Cach 1: Tinh tong diem cua tat ca giam khao
class TinhTongDiem : public CachTinhDiem {
public:
    double tinh(const vector<double>& diem) const {
        double tong = 0;

        for (size_t i = 0; i < diem.size(); i++) {
            tong += diem[i];
        }

        return tong;
    }
};

// Cach 2: Bo diem cao nhat va thap nhat neu co tu 3 giam khao
class TinhBoCT : public CachTinhDiem {
public:
    double tinh(const vector<double>& diem) const {
        if (diem.empty()) return 0;

        vector<double> ds = diem;
        sort(ds.begin(), ds.end());

        double tong = 0;

        if (ds.size() >= 3) {
            for (size_t i = 1; i < ds.size() - 1; i++) {
                tong += ds[i];
            }

            return tong / (ds.size() - 2);
        }

        for (size_t i = 0; i < ds.size(); i++) {
            tong += ds[i];
        }

        return tong / ds.size();
    }
};

// Cach 3: Tinh diem trung binh co trong so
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

// ==================== LOP VONG THI ====================

class VongThi {
protected:
    string maVong, tenVong;
    int thoiGian;
    double diemToiDa;
    double diemDat;

private:
    // Cam copy de tranh ro ri bo nho
    VongThi(const VongThi&);
    VongThi& operator=(const VongThi&);

public:
    VongThi() : thoiGian(0), diemToiDa(10.0), diemDat(7.0) {}

    virtual ~VongThi() {}

    virtual string loaiVong() const = 0;

    // Goi y them khi giam khao nhap diem (vd: vong trac nghiem nhap so cau dung)
    virtual string goiYNhap() const { return ""; }

    // Doi gia tri giam khao nhap thanh diem hop le, tra ve -1 neu khong hop le
    virtual double quyDoiDiem(double diemNhap) const {
        if (diemNhap < 0 || diemNhap > diemToiDa) return -1;
        return diemNhap;
    }

    virtual void nhap() {
        cout << "\nNhap thong tin vong thi\n";

        maVong = nhapChuoi("Ma vong: ");
        tenVong = nhapChuoi("Ten vong: ");
        thoiGian = nhapSoNguyen("Thoi gian (phut): ", 1, 1000);
        diemDat = nhapSoThuc("Nhap diem dat: ", 0, 10.0);
    }

    virtual void xuat() const {
        cout << "Ma vong: " << maVong << endl;
        cout << "Ten vong: " << tenVong << endl;
        cout << "Loai vong: " << loaiVong() << endl;
        cout << "Thoi gian: " << thoiGian << " phut\n";
        cout << "Diem toi da: " << diemToiDa << '\n';
        cout << "Diem dat: " << diemDat << '\n';
    }

    // Ham ao cham diem: tong hop diem cac giam khao theo cach tinh da chon
    virtual double ChamDiem(const vector<double>& diem,
                            CachTinhDiem& cach) const {
        return cach.tinh(diem);
    }

    // Ham ao dieu kien di tiep
    virtual bool DieuKienDi(double diem, int hang) const {
        return diem >= diemDat;
    }

    virtual string ketLuan(double diem, int hang) const {
        if (DieuKienDi(diem, hang)) {
            return "DUOC DI TIEP";
        }

        return "BI LOAI";
    }

    string getTen() const {
        return tenVong;
    }
};

class VongTracNghiem : public VongThi {
private:
    int soCauHoi;
    int thoiGianLamBai;
    double diemMoiCau;

public:
    VongTracNghiem() : soCauHoi(0), thoiGianLamBai(0), diemMoiCau(1) {}

    string loaiVong() const override {
        return "VONG TRAC NGHIEM";
    }

    string goiYNhap() const override { return " (so cau dung)"; }

    void nhap() override {
        VongThi::nhap();

        soCauHoi = nhapSoNguyen("Nhap so cau hoi: ", 1, 1000);
        thoiGianLamBai = nhapSoNguyen("Nhap thoi gian lam bai (phut): ", 1, 1000);
        diemMoiCau = nhapSoThuc("Nhap diem moi cau: ", 0.1, 10.0);

        diemToiDa = soCauHoi * diemMoiCau;
    }

    void xuat() const override {
        VongThi::xuat();
        cout << "So cau hoi: " << soCauHoi << '\n';
        cout << "Thoi gian lam bai: " << thoiGianLamBai << " phut\n";
        cout << "Diem moi cau: " << diemMoiCau << '\n';
        cout << "Nhap diem cho thi sinh bang SO CAU TRA LOI DUNG.\n";
    }

    double quyDoiDiem(double soCauDung) const override {
        if (soCauDung < 0 || soCauDung > soCauHoi ||
            soCauDung != static_cast<int>(soCauDung)) return -1;
        return soCauDung * diemMoiCau;
    }

    bool DieuKienDi(double diem, int hang) const override {
        return true; // Chua loai o vong trac nghiem
    }
};

class VongThucHanh : public VongTracNghiem {
private:
    string tenBai;
    string yeuCau;
    int thoiGianLamBai;

public:
    VongThucHanh() : thoiGianLamBai(0) {}

    string loaiVong() const override {
        return "VONG THUC HANH";
    }

    // Ghi de de goi lai cach cham diem cua VongThi (khong dung so cau dung cua VongTracNghiem)
    string goiYNhap() const override {
        return VongThi::goiYNhap();
    }

    double quyDoiDiem(double diemNhap) const override {
        return VongThi::quyDoiDiem(diemNhap);
    }

    void nhap() override {
        VongThi::nhap();

        tenBai = nhapChuoi("Ten bai thuc hanh: ");
        thoiGianLamBai = nhapSoNguyen("Thoi gian lam bai (phut): ", 1, 1000);
        yeuCau = nhapChuoi("Yeu cau bai thi: ");
    }

    void xuat() const override {
        VongThi::xuat();

        cout << "Ten bai: " << tenBai << endl;
        cout << "Thoi gian lam bai: " << thoiGianLamBai << " phut\n";
        cout << "Yeu cau: " << yeuCau << endl;
    }

    // Xet TOP 10 sau ca hai vong dau
    bool DieuKienDi(double diem, int hang) const override {
        return true;
    }
};

class VongChungKet : public VongThucHanh {
private:
    string hinhThuc;
    int soGiamKhao;
    string tieuChi;

public:
    VongChungKet() : soGiamKhao(1) {}

    string loaiVong() const override {
        return "VONG CHUNG KET";
    }

    void nhap() override {
        VongThi::nhap();

        hinhThuc = nhapChuoi("Hinh thuc thi: ");
        soGiamKhao = nhapSoNguyen("So giam khao: ", 1, 20);
        tieuChi = nhapChuoi("Tieu chi danh gia: ");
    }

    void xuat() const override {
        VongThi::xuat();

        cout << "Hinh thuc thi: " << hinhThuc << endl;
        cout << "So giam khao: " << soGiamKhao << endl;
        cout << "Tieu chi: " << tieuChi << endl;
    }

    bool DieuKienDi(double diem, int hang) const override {
        return diem >= diemDat;
    }

    string ketLuan(double diem, int hang) const override {
        if (DieuKienDi(diem, hang)) {
            return "DAT CHUNG KET";
        }

        return "CHUA DAT";
    }
};

// ==================== FACTORY TAO VONG THI  ====================

class VongThiFactory {
public:
    // Tra ve con tro moi , NULL neu loai sai
    static VongThi* taoVongThi(int loai) {
        if (loai == 1) return new VongTracNghiem();
        if (loai == 2) return new VongThucHanh();
        if (loai == 3) return new VongChungKet();
        return NULL;
    }
};

// ==================== LOP GIAM KHAO ====================

class GiamKhao {
private:
    string ma;
    string ten;
    double trongSo;
    
public:
    GiamKhao() : trongSo(1) {}

    GiamKhao(string m, string t, double ts) : ma(m), ten(t), trongSo(ts) {}

    void nhap() {
        ma = nhapChuoi("Ma giam khao: ");
        ten = nhapChuoi("Ten giam khao: ");
        trongSo = nhapSoThuc("Trong so (0.1-10): ", 0.1, 10);
    }

    // Hien thi ma va ten giam khao
    void xuat() const {
        cout << "Ma giam khao: " << ma << endl;
        cout << "Ten giam khao: " << ten << endl;
        cout << "Trong so: " << trongSo << endl;
    }

    string getMa() const { return ma; }
    string getTen() const { return ten; }
    double getTrongSo() const { 
		return trongSo; 
	}
    void setTrongSo(double ts) { 
		trongSo = ts; 
		}    

    // Giam khao cham diem cho 1 thi sinh trong vong thi, nhap lai neu khong hop le
    double chamDiem(const VongThi* vong) const {
        double diemNhap, diem;

        do {
            cout << "Giam khao " << ma << " - " << ten
                 << " cham diem" << vong->goiYNhap() << ": ";

            if (!(cin >> diemNhap)) {
                if (cin.eof()) exit(0);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                diemNhap = -1;
            }

            diem = vong->quyDoiDiem(diemNhap);
            if (diem < 0) cout << "Diem khong hop le, vui long nhap lai!\n";
        } while (diem < 0);

        return diem;
    }
};

// ==================== KET QUA MOT VONG + FUNCTOR SO SANH ====================

struct KetQuaVong {
    ThiSinh* ts;
    double diem;
    int hang;
};

struct SoSanhKetQuaGiam {
    bool operator()(const KetQuaVong& a, const KetQuaVong& b) const {
        return a.diem > b.diem;
    }
};

struct SoSanhTongDiemGiam {
    bool operator()(const ThiSinh* a, const ThiSinh* b) const {
        return *a < *b;
    }
};

// ==================== LOP QUAN LY GIAI THI ====================

class GiaiThi {
private:
    string tenGiai;
    vector<VongThi*> dsVong;        // SO HUU -> delete trong destructor
    vector<ThiSinh*> dsThiSinh;     // SO HUU -> delete trong destructor
    vector<GiamKhao> dsGiamKhao;

    // Cam copy de tranh ro ri bo nho
    GiaiThi(const GiaiThi&);
    GiaiThi& operator=(const GiaiThi&);

    // Chon cach tinh diem, tra ve doi tuong moi 
    CachTinhDiem* chonCachTinh()  {
        cout << "\n===== CHON CACH TINH DIEM =====\n";
        cout << "1. Tinh tong diem\n";
        cout << "2. Bo diem cao nhat va thap nhat\n";
        cout << "3. Tinh diem trung binh co trong so\n";

        int luaChon = nhapSoNguyen("Lua chon: ", 1, 3);

        if (luaChon == 1) return new TinhTongDiem();
        if (luaChon == 2) return new TinhBoCT();

        vector<double> dsTrongSo;
        for (size_t i = 0; i < dsGiamKhao.size(); i++) {
            cout << "Giam khao " << dsGiamKhao[i].getTen() << " - ";
            double w = nhapSoThuc("Trong so (0.1-10): ", 0.1, 10);
            dsGiamKhao[i].setTrongSo(w);
            dsTrongSo.push_back(w);
        }
       
        return new TinhTrongSo(dsTrongSo);
    }

public:
    explicit GiaiThi(const string& ten = "Giai thi") : tenGiai(ten) {}

    ~GiaiThi() {
        for (size_t i = 0; i < dsVong.size(); ++i) {
            delete dsVong[i];
            dsVong[i] = NULL;
        }
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            delete dsThiSinh[i];
            dsThiSinh[i] = NULL;
        }
    }

    void themThiSinh() {
        cout << "\n1. Thi sinh ca nhan\n2. Thi sinh doi\n";
        int loai = nhapSoNguyen("Chon loai: ", 1, 2);

        ThiSinh* ts = NULL;
        if (loai == 1) ts = new ThiSinhCaNhan();
        else ts = new ThiSinhDoi();

        ts->nhap();

        // Kiem tra trung ma
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            if (dsThiSinh[i]->maTS == ts->maTS) {
                cout << "Ma thi sinh da ton tai!\n";
                delete ts;         
                return;
            }
        }

        dsThiSinh.push_back(ts);
        cout << "Dang ky thi sinh thanh cong!\n";
    }

    void dangKyGiamKhao() {
        cout << "\n--- DANG KY GIAM KHAO ---\n";
        int soLuong = nhapSoNguyen("Nhap so luong giam khao (1-20): ", 1, 20);

        dsGiamKhao.clear();   // nhap lai se thay danh sach cu
        for (int i = 0; i < soLuong; ++i) {
            cout << "\nGiam khao thu " << i + 1 << ":\n";
            GiamKhao gk;
            gk.nhap();
            dsGiamKhao.push_back(gk);
        }

        cout << "\n===== DANH SACH GIAM KHAO =====\n";
        for (size_t i = 0; i < dsGiamKhao.size(); ++i) {
            dsGiamKhao[i].xuat();
            cout << "-------------------------\n";
        }
    }

    void themVongThi() {
        cout << "\n1. Trac nghiem\n2. Thuc hanh\n3. Chung ket\n";
        int loai = nhapSoNguyen("Chon loai: ", 1, 3);

        VongThi* vong = VongThiFactory::taoVongThi(loai);
        if (!vong) {
            cout << "Loai vong thi khong hop le!\n";
            return;
        }

        vong->nhap();
        dsVong.push_back(vong);
        cout << "Them vong thi thanh cong!\n";
    }

    void xuatDanhSachThiSinh() const {
        cout << "\n===== DANH SACH THI SINH =====\n";
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh!\n";
            return;
        }
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            dsThiSinh[i]->xuat();
            cout << "--------------------------\n";
        }
    }

    void toChucVong(int idx) {
        if (idx < 0 || idx >= static_cast<int>(dsVong.size())) {
            cout << "So thu tu vong thi khong hop le!\n";
            return;
        }
        if (dsGiamKhao.empty()) {
            cout << "Chua co giam khao!\n";
            return;
        }
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh!\n";
            return;
        }

        VongThi* vong = dsVong[idx];
        cout << "\n========== VONG " << idx + 1 << " ==========\n";
        vong->xuat();

        CachTinhDiem* cach = chonCachTinh();

        // Cham diem tat ca thi sinh con thi
        vector<KetQuaVong> dsKetQua;
        cout << "\n===== BAT DAU CHAM THI =====\n";

        for (size_t t = 0; t < dsThiSinh.size(); ++t) {
            ThiSinh* ts = dsThiSinh[t];
            if (!ts->conThi) continue;

            vector<double> diemGK;
            cout << "\nCham diem thi sinh: " << ts->tenTS << '\n';

            for (size_t g = 0; g < dsGiamKhao.size(); ++g) {
                diemGK.push_back(dsGiamKhao[g].chamDiem(vong));
            }

            KetQuaVong kq;
            kq.ts = ts;
            kq.diem = vong->ChamDiem(diemGK, *cach);
            kq.hang = 0;
            dsKetQua.push_back(kq);
        }

        delete cach;

        if (dsKetQua.empty()) {
            cout << "Khong con thi sinh nao du dieu kien thi!\n";
            return;
        }

        // Xep hang trong vong
        sort(dsKetQua.begin(), dsKetQua.end(), SoSanhKetQuaGiam());

        cout << "\n===== BANG XEP HANG VONG " << idx + 1 << " =====\n";
        cout << fixed << setprecision(2);

        for (size_t i = 0; i < dsKetQua.size(); ++i) {
            if (i == 0) {
                dsKetQua[i].hang = 1;
            } else if (dsKetQua[i].diem == dsKetQua[i - 1].diem) {
                dsKetQua[i].hang = dsKetQua[i - 1].hang;
            } else {
                dsKetQua[i].hang = static_cast<int>(i) + 1;
            }

            ThiSinh* ts = dsKetQua[i].ts;
            ts->diemCacVong.push_back(dsKetQua[i].diem);

            bool diTiep = vong->DieuKienDi(dsKetQua[i].diem, dsKetQua[i].hang);
            if (!diTiep) ts->conThi = false;

            cout << "\nMa thi sinh: " << ts->maTS;
            cout << "\nTen thi sinh: " << ts->tenTS;
            cout << "\nHang: " << dsKetQua[i].hang;
            cout << "\nDiem: " << dsKetQua[i].diem;
            cout << "\nKet qua: "
                 << vong->ketLuan(dsKetQua[i].diem, dsKetQua[i].hang);
            cout << "\n-------------------------\n";
        }
    }

    void xepHang() const {
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh de xep hang!\n";
            return;
        }

        vector<const ThiSinh*> bxh;
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            bxh.push_back(dsThiSinh[i]);
        }

        sort(bxh.begin(), bxh.end(), SoSanhTongDiemGiam());

        cout << "\n===== BANG XEP HANG: " << tenGiai << " =====\n";
        int hang = 1;
        for (size_t i = 0; i < bxh.size(); ++i) {
            if (i > 0 && bxh[i]->tongDiem() != bxh[i - 1]->tongDiem())
                hang = static_cast<int>(i) + 1;

            cout << "Hang " << hang << ": ";
            cout << bxh[i]->maTS << " | " << bxh[i]->tenTS
                 << " | Tong diem: " << fixed << setprecision(2)
                 << bxh[i]->tongDiem()
                 << " | " << (bxh[i]->conThi ? "Con thi" : "Bi loai") << '\n';
        }
    }

    // Xet TOP 10 dua tren tong diem cua hai vong dau
    void xetTop10() {
        vector<ThiSinh*> dsXet;
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            ThiSinh* ts = dsThiSinh[i];
            if (ts->diemCacVong.size() >= 2) dsXet.push_back(ts);
        }
        if (dsXet.empty()) {
            cout << "Khong co thi sinh de xet chung ket!\n";
            return;
        }
        sort(dsXet.begin(), dsXet.end(), SoSanhTongDiemGiam());
        size_t viTri = min(static_cast<size_t>(10), dsXet.size()) - 1;
        double diemChuan = dsXet[viTri]->tongDiem();
        cout << "\n===== KET QUA XET TOP 10 =====\n";
        for (size_t i = 0; i < dsXet.size(); ++i) {
            ThiSinh* ts = dsXet[i];
            if (i < 10 || ts->tongDiem() == diemChuan) {
                ts->conThi = true;
                cout << i + 1 << ". " << ts->tenTS << " - Tong diem: " << ts->tongDiem() << " - VAO CHUNG KET\n";
            } else {
                ts->conThi = false;
                cout << i + 1 << ". " << ts->tenTS << " - Tong diem: " << ts->tongDiem() << " - BI LOAI\n";
            }
        }
    }

    void chayGiai() {
        if (dsVong.size() != 3) {
            cout << "Cuoc thi phai co dung 3 vong: Trac nghiem, Thuc hanh, Chung ket!\n";
            return;
        }
        if (dsThiSinh.empty()) { cout << "Chua co thi sinh!\n"; return; }
        if (dsGiamKhao.empty()) { cout << "Chua co giam khao!\n"; return; }
        if (dsVong[0]->loaiVong() != "VONG TRAC NGHIEM" ||
            dsVong[1]->loaiVong() != "VONG THUC HANH" ||
            dsVong[2]->loaiVong() != "VONG CHUNG KET") {
            cout << "Thu tu vong thi khong hop le!\n";
            return;
        }
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            dsThiSinh[i]->diemCacVong.clear();
            dsThiSinh[i]->conThi = true;
        }
        cout << "\n===== BAT DAU VONG TRAC NGHIEM =====\n";
        toChucVong(0);
        cout << "\n===== BAT DAU VONG THUC HANH =====\n";
        toChucVong(1);
        xetTop10();
        cout << "\n===== BAT DAU VONG CHUNG KET =====\n";
        toChucVong(2);
        xepHang();
    }
    int soVong() const {
        return static_cast<int>(dsVong.size());
    }
};

// ==================== HAM MAIN ====================

int main() {
    GiaiThi giai("CUOC THI TAI NANG");
    int chon;

    do {
        cout << "\n========== MENU QUAN LY CUOC THI ==========\n";
        cout << "1. Dang ky thi sinh\n";
        cout << "2. Dang ky giam khao\n";
        cout << "3. Xuat danh sach thi sinh\n";
        cout << "4. Chay toan bo cuoc thi\n";
        cout << "5. Xem bang xep hang\n";
        cout << "6. Them vong thi\n";
        cout << "0. Thoat\n";

        chon = nhapSoNguyen("Nhap lua chon: ", 0, 6);

        switch (chon) {
        case 1:
            giai.themThiSinh();
            break;
        case 2:
            giai.dangKyGiamKhao();
            break;
        case 3:
            giai.xuatDanhSachThiSinh();
            break;
        
        case 4:
            giai.chayGiai();
            break;
        case 5:
            giai.xepHang();
            break;
        case 6:
            giai.themVongThi();
            break;
        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }
    } while (chon != 0);

    return 0;
}
