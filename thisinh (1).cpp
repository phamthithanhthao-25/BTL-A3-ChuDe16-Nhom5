#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <set>
#include <sstream>
using namespace std;

// ======================= THI SINH =======================
class ThiSinh {
public:
    string maTS, tenTS;
    vector<double> diemCacVong;
    bool conThi;
    static set<string> dsMaTS;//static doi tuong ThiSinh, ThiSinhCaNhan, ThiSinhDoi chung..neu 1 thisinh dki a01 thi thisinh2 nhap a01 se bao trung

    ThiSinh() : conThi(true) {}
    virtual ~ThiSinh() {}

    // Nhap thanh cong -> true. Ten rong -> bao loi, huy, KHONG hoi tiep thuoc tinh nao nua
    virtual bool nhap() {
        string ma;
        while (true) {
            cout << "Nhap ma : ";
            getline(cin, ma);
            if (ma.empty())                cout << "Ma khong duoc de trong!\n";
            else if (dsMaTS.count(ma))     cout << "Ma thi sinh da ton tai, nhap ma khac!\n";
            else break;
        }

        string ten;
        cout << "Nhap ten : ";
        getline(cin, ten);
        if (ten.empty()) {
            cout << "Ten thi sinh khong duoc de trong! Huy dang ky.\n";
            return false;
        }
        maTS = ma;
        tenTS = ten;
        return true;
    }

    // Chi ghi nhan ma khi TOAN BO thong tin da nhap xong
    bool dangKy() {
        if (!nhap()) return false;
        dsMaTS.insert(maTS);
        return true;
    }

    virtual void xuat() const {
        cout << "Ma thi sinh: " << maTS << '\n';
        cout << "Ten thi sinh: " << tenTS << '\n';
        cout << "Tong diem: " << fixed << setprecision(2) << tongDiem() << '\n';
        cout << "Trang thai: " << (conThi ? "Dang thi" : "Bi loai") << '\n';
    }

    double tongDiem() const {
        double tong = 0;
        for (size_t i = 0; i < diemCacVong.size(); ++i) tong += diemCacVong[i];
        return tong;
    }
};

set<string> ThiSinh::dsMaTS;


class ThiSinhCaNhan : public ThiSinh {
protected:                                          // protected de ThiSinhDoi dung duoc
    string ngaySinh, gioiTinh, truongHoc;
    virtual string tenLoai() const { return "CA NHAN"; }

public:
    bool nhap() override {
        cout << "\n--- DANG KY THI SINH " << tenLoai() << " ---\n";
        if (!ThiSinh::nhap()) return false;         // ten rong -> dung ngay

        cout << "Nhap ngay sinh: ";
        getline(cin, ngaySinh);
        cout << "Nhap gioi tinh: ";
        getline(cin, gioiTinh);
        cout << "Nhap truong hoc: ";
        getline(cin, truongHoc);
        return true;
    }

    void xuat() const override {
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
    string tenLoai() const override { return "DOI (thong tin doi truong)"; }

public:
    bool nhap() override {
        if (!ThiSinhCaNhan::nhap()) return false;   // ten rong -> khong hoi them gi

        int n = 0;
        while (true) {
            string s;
            cout << "Nhap so luong thanh vien (lon hon 0): ";
            getline(cin, s);
            istringstream iss(s);
            char thua;
            if ((iss >> n) && !(iss >> thua) && n > 0) break;
            cout << "So luong khong hop le!\n";
        }

        danhSachThanhVien.clear();
        for (int i = 0; i < n; ++i) {
            string ten;
            while (true) {
                cout << "Nhap ten thanh vien " << i + 1 << ": ";
                getline(cin, ten);
                if (!ten.empty()) break;
                cout << "Ten thanh vien khong duoc de trong!\n";
            }
            danhSachThanhVien.push_back(ten);
        }
        return true;
    }

    void xuat() const override {
        ThiSinhCaNhan::xuat();
        cout << "Danh sach thanh vien:\n";
        for (size_t i = 0; i < danhSachThanhVien.size(); ++i)
            cout << i + 1 << ". " << danhSachThanhVien[i] << '\n';
    }
};

