#ifndef NHANVIENBANHANG_H
#define NHANVIENBANHANG_H

#include "Nguoi.h"
using namespace std;

class NhanVienBanHang : public Nguoi {
protected:
    string LayThuMucDuLieu() override;
    string LayTenVaiTro() override;

public:
    NhanVienBanHang();
    NhanVienBanHang(string Id, string Mk, string HoTen = "");
    ~NhanVienBanHang() override;

    void HienThiMenu() override;

private:
    void TimKiemThongTinKhachHang();
    void LapHoaDonBanHang();
    void TuVanBanHang();
};

#endif // NHANVIENBANHANG_H
