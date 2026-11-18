#pragma once
#ifndef MATHANG_H
#define MATHANG_H

#include <string>
using namespace std;

class MatHang {
protected:
    string MaSP;
    string TenSP;
    double GiaNhap;
    double GiaBan;
public:
    MatHang();
    MatHang(string MaSP, string TenSP, double GiaNhap, double GiaBan);
    virtual ~MatHang();

    // ----- Getter -----
    string GetMaSP();
    string GetTenSP();
    double GetGiaNhap();
    double GetGiaBan();

    // ----- Setter -----
    void SetMaSP(string MaSP);
    void SetTenSP(string TenSP);
    void SetGiaNhap(double GiaNhap);
    void SetGiaBan(double GiaBan);

    virtual void HienThiThongTin();
};

#endif // MATHANG_H
