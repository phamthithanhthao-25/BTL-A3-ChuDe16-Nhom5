#ifdef CACHTINHDIEM_H
#ifndef CACHTINHDIEM_H

#include<vector>
class CachTinhDiem {
public:
    virtual double tinh(const std::vector<double>& diem) const = 0;
    virtual ~CachTinhDiem() {}
};
// Tinh tong diem cua tat ca giam khao
class TinhTongDiem : public CachTinhDiem {
public:
    double tinh(const std::vector<double>& diem) const;
};
// Bo diem cao nhat va thap nhat neu co tu 3 giam khao
class TinhBoCaoThap : public CachTinhDiem {
public:
    double tinh(const std::vector<double>& diem) const;
};
// Tinh diem trung binh co trong so
class TinhTrongSo : public CachTinhDiem {
private:
    std::vector<double> trongSo;

public:
    TinhTrongSo(const std::vector<double>& ts);
    double tinh(const std::vector<double>& diem) const;
};

#endif