#include "HoaDon.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <random>

using namespace std;
namespace fs = filesystem;

HoaDon::HoaDon() : MaHoaDon(""), MaKhachHang(""), MaNhanVien(""), NgayLap(""), TongTien(0), DoanhThu(0) {}

HoaDon::HoaDon(string MaHoaDon, string MaKhachHang, string MaNhanVien, string NgayLap,
               double TongTien, double DoanhThu, const vector<string>& DsSanPham)
    : MaHoaDon(MaHoaDon), MaKhachHang(MaKhachHang), MaNhanVien(MaNhanVien),
      NgayLap(NgayLap), TongTien(TongTien), DoanhThu(DoanhThu), DanhSachSanPham(DsSanPham) {}

// ----- Getter -----
string HoaDon::GetMaHoaDon() { return MaHoaDon; }
string HoaDon::GetMaKhachHang() { return MaKhachHang; }
string HoaDon::GetMaNhanVien() { return MaNhanVien; }
string HoaDon::GetNgayLap() { return NgayLap; }
double HoaDon::GetTongTien() { return TongTien; }
double HoaDon::GetDoanhThu() { return DoanhThu; }

// ----- Setter -----
void HoaDon::SetMaHoaDon(string MaHoaDon) { this->MaHoaDon = MaHoaDon; }
void HoaDon::SetMaKhachHang(string MaKhachHang) { this->MaKhachHang = MaKhachHang; }
void HoaDon::SetMaNhanVien(string MaNhanVien) { this->MaNhanVien = MaNhanVien; }
void HoaDon::SetNgayLap(string NgayLap) { this->NgayLap = NgayLap; }
void HoaDon::SetTongTien(double TongTien) { this->TongTien = TongTien; }
void HoaDon::SetDoanhThu(double DoanhThu) { this->DoanhThu = DoanhThu; }
void HoaDon::ThemSanPham(const string& MoTaSanPham) { DanhSachSanPham.push_back(MoTaSanPham); }

void HoaDon::LuuFile() {
    string ThuMuc = "DataHoaDon";
    fs::create_directories(ThuMuc);

    string TenFile = ThuMuc + "/HD_" + MaHoaDon + ".txt";

    ofstream File(TenFile);
    if (!File.is_open()) {
        cout << "\n";
        InThongBaoForm("Không thể tạo file hóa đơn!", LOAI_LOI);
        return;
    }

    File << "Ma Hoa Don: HD_" << MaHoaDon << "\n";
    File << "Ma Khach Hang: " << MaKhachHang << "\n";
    File << "Ma Nhan Vien: " << MaNhanVien << "\n";
    File << "Ngay Lap: " << NgayLap << "\n";
    if (!DanhSachSanPham.empty()) {
        File << "So Luong: " << DanhSachSanPham.size() << "\n";
    }
    File << fixed << setprecision(0);
    File << "Tong Tien: " << TongTien << "\n";
    File << "Doanh Thu: " << DoanhThu << "\n";
    for (const string& Sp : DanhSachSanPham) {
        File << "San Pham: " << Sp << "\n";
    }
    File.close();

    cout << "\n";
    InThongBaoForm("Đã lưu hóa đơn thành công: " + TenFile, LOAI_THANH_CONG);
}

void HoaDon::InHoaDon() {
    string TenFile = "DataHoaDon/HD_" + MaHoaDon + ".txt";

    ifstream File(TenFile);
    if (!File.is_open()) {
        InThongBaoForm("Không tìm thấy hóa đơn " + TenFile + "!", LOAI_LOI);
        return;
    }

    VeTieuDeForm("NỘI DUNG HÓA ĐƠN", "", 58);
    string Dong;
    while (getline(File, Dong)) {
        InDongTrongKhungForm(Dong, 58);
    }
    File.close();
}

string HoaDon::TaoMaHoaDonNgauNhien() {
    string ThuMuc = "DataHoaDon";
    fs::create_directories(ThuMuc);

    static mt19937 BoSinh(random_device{}());
    uniform_int_distribution<int> PhanPhoi(100000, 999999);

    while (true) {
        string MaMoi = to_string(PhanPhoi(BoSinh));
        if (!fs::exists(ThuMuc + "/HD_" + MaMoi + ".txt")) {
            return MaMoi;
        }
    }
}
