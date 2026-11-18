#ifndef KHOHANG_H
#define KHOHANG_H

#include <string>
#include <vector>
using namespace std;

struct LichSuBanMatHang {
    string MaKhachHang;
    double GiaBan;
};

struct ThongTinMatHang {
    string TenMatHang;
    string SoSeri;
    double GiaNhap;
    double GiaBan;
    bool DaBan;
    string MaKhachHangDaMua;
    vector<LichSuBanMatHang> LichSuBan;
};

vector<ThongTinMatHang> DocToanBoKhoHang();

void XuatDanhSachKhoHang(bool HienGiaNhap);

void TuVanBanHang();

#endif // KHOHANG_H
