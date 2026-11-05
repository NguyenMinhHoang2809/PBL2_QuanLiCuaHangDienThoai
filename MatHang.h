#pragma once
#ifndef MATHANG_H
#define MATHANG_H

#include <string>
using namespace std;

// ============================================================
// Lop co so MatHang - dai dien cho mot mat hang bat ky trong kho.
// Lop dan xuat: DienThoai
// ============================================================
class MatHang {
protected:
    string maSP;
    string tenSP;
    double giaNhap;
    double giaBan;

public:
    MatHang();
    MatHang(string maSP, string tenSP, double giaNhap, double giaBan);
    virtual ~MatHang();

    // ----- Getter -----
    std::string getMaSP() const;
    std::string getTenSP() const;
    double getGiaNhap() const;
    double getGiaBan() const;

    // ----- Setter -----
    void setMaSP(std::string maSP);
    void setTenSP(std::string tenSP);
    void setGiaNhap(double giaNhap);
    void setGiaBan(double giaBan);

    // Ham ao - cac lop con co the (nhung khong bat buoc) ghi de lai
    // de bo sung thong tin rieng (vd: loai san pham)
    virtual void hienThiThongTin();
};

#endif // MATHANG_H

