#ifndef TienIch_H
#define TienIch_H

#include <string>
#include <vector>
using namespace std;

string LayNgayHeThong();

bool TimMatHangTheoSoSeri(const string& SoSeri, string& TenMatHangRa,
                          double& GiaNhapRa, double& GiaBanRa, bool& DaBanRoi);

void DanhDauMatHangDaBan(const string& SoSeri, const string& MaKhachHang);

bool SoSeriDaTonTai(const string& SoSeri);

string LayDuongDanMatHangTheoSoSeri(const string& SoSeri);

string ChuanHoaTenThuMuc(const string& Ten);

string DinhDangTien(double SoTien);

void ClearScreen();

void PauseScreen();

struct HuyThaoTac {};

int NhapSoNguyen(const string& ThongBao);

double NhapSoThucKhongAm(const string& ThongBao);

void KhoiTaoConsole();

void CaiDatHinhNenWindowsTerminal();

int DoRongHienThi(const string& S);

int LayChieuRongConsole();
int TinhLeTraiCanGiua(int ChieuRongKhoi);

enum LoaiThongBaoForm {
    LOAI_THONG_TIN,
    LOAI_GHI_CHU,
    LOAI_LOI,
    LOAI_THANH_CONG
};

void VeTieuDeForm(const string& TieuDe,
                  const string& GhiChu = "",
                  int RongKhung = 56);

void InDongCanGiua(const string& NoiDung, const char* MaMauANSI = "");

void InDongTrongKhungForm(const string& NoiDung,
                          int RongKhung = 56,
                          const char* MaMauANSI = "\033[48;5;236m\033[97m");

void InThongBaoForm(const string& NoiDung,
                    LoaiThongBaoForm Loai = LOAI_THONG_TIN);

void InTruongDaNhapForm(const string& Nhan,
                        const string& GiaTri,
                        int RongKhung = 56,
                        int RongNhan = 22);

string NhapChuoiForm(const string& Nhan,
                     const string& ThongBaoLoi = "",
                     bool ChoPhepRong = false,
                     int RongKhung = 56,
                     int RongNhan = 22);

void XoaDongTruocForm(int SoDong = 1);

string NhapDongKemThongBaoLoi(const string& NhanDe, const string& ThongBaoLoi);

int ChonMenu(const string& TieuDe, const vector<string>& CacMuc);
int ChonMenuConsole(const string& TieuDe, const vector<string>& CacMuc);

#endif // TienIch_H
