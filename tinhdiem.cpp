#include "cachtinhdiem.h"
#include <algorithm>
using namespace std;

double TinhTongDiem::tinh(const vector<double>& diem) const {
    double tong = 0;
    size_t i;
    for (i = 0; i < diem.size(); i++)
        tong += diem[i];
    return tong;
}

double TinhBoCaoThap::tinh(const vector<double>& diem) const {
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

TinhTrongSo::TinhTrongSo(const vector<double>& ts) {
    trongSo = ts;
}

double TinhTrongSo::tinh(const vector<double>& diem) const {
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