#include "KhachHang.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <stack>

using namespace std;
namespace fs = filesystem;

KhachHang::KhachHang() : Nguoi() {}

KhachHang::KhachHang(string Id, string Mk, string HoTen) : Nguoi(Id, Mk, HoTen) {}

KhachHang::~KhachHang() {}

string KhachHang::LayThuMucDuLieu() { return "DataKhachHang"; }
string KhachHang::LayTenVaiTro()    { return "Khách hàng"; }

static string CanTraiUTF8(const string& S, int RongCot) {
    int HienThi = DoRongHienThi(S);
    if (HienThi >= RongCot) return S;
    return S + string(RongCot - HienThi, ' ');
}

static string CatKhoangTrangDau(const string& S) {
    size_t Vt = S.find_first_not_of(" \t");
    return (Vt == string::npos) ? "" : S.substr(Vt);
}

void KhachHang::XemLichSuMuaHang() {
    ClearScreen();
    int RongBang = 72;
    string ThongTinPhu = "Khách hàng: " + GetID();
    if (!GetHoTen().empty() && GetHoTen() != "(Chưa cập nhật)") {
        ThongTinPhu += " - " + GetHoTen();
    }
    ThongTinPhu += " (Mới nhất trước - LIFO)";
    VeTieuDeForm("LỊCH SỬ MUA HÀNG", ThongTinPhu, RongBang);

    string ThuMucHoaDon = "DataHoaDon";
    stack<string> LichSuHoaDon;

    if (fs::exists(ThuMucHoaDon) && fs::is_directory(ThuMucHoaDon)) {
        for (const auto& Entry : fs::directory_iterator(ThuMucHoaDon)) {
            if (!Entry.is_regular_file()) continue;

            string DuongDanFile = Entry.path().string();
            ifstream FileDoc(DuongDanFile);
            if (!FileDoc.is_open()) continue;

            bool ThuocVeKhachNay = false;
            string Dong;
            while (getline(FileDoc, Dong)) {
                if (Dong.rfind("Ma Khach Hang:", 0) == 0) {
                    string MaKH = CatKhoangTrangDau(Dong.substr(Dong.find(":") + 1));
                    if (MaKH == GetID()) {
                        ThuocVeKhachNay = true;
                    }
                    break;
                }
            }
            FileDoc.close();

            if (ThuocVeKhachNay) {
                LichSuHoaDon.push(DuongDanFile);
            }
        }
    }

    if (LichSuHoaDon.empty()) {
        InThongBaoForm("Bạn chưa có hóa đơn mua hàng nào.", LOAI_GHI_CHU);
        return;
    }

    int LeTrai = TinhLeTraiCanGiua(RongBang);
    string KhoangLe(LeTrai, ' ');

    string TieuDeCot = "  " + CanTraiUTF8("Mã Hóa đơn", 16)
                     + CanTraiUTF8("Nhân viên bán", 18)
                     + CanTraiUTF8("Ngày lập", 16)
                     + CanTraiUTF8("Tổng tiền (Triệu VNĐ)", 20);
    cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

    int Stt = 0;
    while (!LichSuHoaDon.empty()) {
        string DuongDanFile = LichSuHoaDon.top();
        LichSuHoaDon.pop();

        ifstream FileDoc(DuongDanFile);
        if (!FileDoc.is_open()) continue;

        string Dong, MaHD = "(không rõ)", MaNV = "(không rõ)", NgayLap = "(không rõ)", TongTienStr = "0";
        while (getline(FileDoc, Dong)) {
            if (Dong.rfind("Ma Hoa Don:", 0) == 0) {
                MaHD = CatKhoangTrangDau(Dong.substr(Dong.find(":") + 1));
            } else if (Dong.rfind("Ma Nhan Vien:", 0) == 0) {
                MaNV = CatKhoangTrangDau(Dong.substr(Dong.find(":") + 1));
            } else if (Dong.rfind("Ngay Lap:", 0) == 0) {
                NgayLap = CatKhoangTrangDau(Dong.substr(Dong.find(":") + 1));
            } else if (Dong.rfind("Tong Tien:", 0) == 0) {
                TongTienStr = CatKhoangTrangDau(Dong.substr(Dong.find(":") + 1));
            }
        }
        FileDoc.close();

        string HienThiTien = TongTienStr;
        try {
            HienThiTien = DinhDangTien(stod(TongTienStr));
        } catch (...) {}

        Stt++;
        const char* MauNen = (Stt % 2 == 1) ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
        string DongIn = "  " + CanTraiUTF8(MaHD, 16)
                      + CanTraiUTF8(MaNV, 18)
                      + CanTraiUTF8(NgayLap, 16)
                      + CanTraiUTF8(HienThiTien, 20);
        cout << KhoangLe << MauNen << CanTraiUTF8(DongIn, RongBang) << "\033[0m\n";
    }
}

void KhachHang::HienThiMenu() {
    int LuaChon;
    do {
        const vector<string> CacMuc = {
            "Xem lịch sử mua hàng",
            "Xem thông tin cá nhân",
            "Đổi mật khẩu",
            "Đăng xuất"
        };
        int ChiSo = ChonMenu("MENU KHÁCH HÀNG (" + GetID() + ")", CacMuc);
        LuaChon = (ChiSo == static_cast<int>(CacMuc.size()) - 1) ? 0 : ChiSo + 1;

        try {
            switch (LuaChon) {
                case 1:
                    XemLichSuMuaHang();
                    PauseScreen();
                    break;
                case 2:
                    XemThongTinCaNhan();
                    PauseScreen();
                    break;
                case 3:
                    DoiMatKhau();
                    PauseScreen();
                    break;
                case 0:
                    break;
                default:
                    break;
            }
        } catch (const HuyThaoTac&) {
            // Huy thao tac -> quay lai menu
        }
    } while (LuaChon != 0);
}
