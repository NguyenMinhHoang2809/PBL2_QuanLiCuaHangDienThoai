#ifndef KHACHHANG_H
#define KHACHHANG_H

#include "Nguoi.h"
using namespace std;

class KhachHang : public Nguoi {
protected:
    string LayThuMucDuLieu() override;
    string LayTenVaiTro() override;

public:
    KhachHang();
    KhachHang(string Id, string Mk, string HoTen = "");
    ~KhachHang() override;

    void HienThiMenu() override;

private:
    void XemLichSuMuaHang();
};

#endif // KHACHHANG_H
