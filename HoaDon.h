#ifndef HOADON_H
#define HOADON_H

#include <string>
#include <vector>
using namespace std;

class HoaDon {
private:
    string MaHoaDon;
    string MaKhachHang;
    string MaNhanVien;
    string NgayLap;
    double TongTien;
    double DoanhThu;
    vector<string> DanhSachSanPham;

public:
    HoaDon();
    HoaDon(string MaHoaDon, string MaKhachHang, string MaNhanVien,
           string NgayLap, double TongTien, double DoanhThu,
           const vector<string>& DsSanPham = {});
    // ----- Getter -----
    string GetMaHoaDon();
    string GetMaKhachHang();
    string GetMaNhanVien();
    string GetNgayLap();
    double GetTongTien();
    double GetDoanhThu();
    // ----- Setter -----
    void SetMaHoaDon(string MaHoaDon);
    void SetMaKhachHang(string MaKhachHang);
    void SetMaNhanVien(string MaNhanVien);
    void SetNgayLap(string NgayLap);
    void SetTongTien(double TongTien);
    void SetDoanhThu(double DoanhThu);
    void ThemSanPham(const string& MoTaSanPham);
    void LuuFile();
    void InHoaDon();

    // Tao ma hoa don ngau nhien (6 chu so), dam bao khong trung voi hoa don da co
    static string TaoMaHoaDonNgauNhien();
};

#endif // HOADON_H
