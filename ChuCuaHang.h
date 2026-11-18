#ifndef CHUCUAHANG_H
#define CHUCUAHANG_H

#include "Nguoi.h"
using namespace std;

class ChuCuaHang : public Nguoi {
protected:
    string LayThuMucDuLieu() override;
    string LayTenVaiTro() override;

public:
    ChuCuaHang();
    ChuCuaHang(string Id, string Mk, string HoTen = "");
    ~ChuCuaHang() override;

    void HienThiMenu() override;

private:
    void NhapHangHoaMoi();
    void NhapHangLoatTuFile();
    void TimKiemThongTinNhanVien();
    void XemDoanhThuNhanVien();
    void XemDoanhThuTatCaNhanVien(bool TheoNgay);
    void VoHieuHoaTaiKhoanNhanVien();
};

#endif // CHUCUAHANG_H
