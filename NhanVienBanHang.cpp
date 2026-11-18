#include "NhanVienBanHang.h"
#include "Account.h"
#include "HoaDon.h"
#include "TienIch.h"
#include "KhoHang.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <set>
#include <vector>
#include <algorithm>

using namespace std;
namespace fs = filesystem;

NhanVienBanHang::NhanVienBanHang() : Nguoi() {}

NhanVienBanHang::NhanVienBanHang(string Id, string Mk, string HoTen) : Nguoi(Id, Mk, HoTen) {}

NhanVienBanHang::~NhanVienBanHang() {}

string NhanVienBanHang::LayThuMucDuLieu() { return "DataNhanVien"; }
string NhanVienBanHang::LayTenVaiTro()    { return "Nhân viên bán hàng"; }

static string CanTraiUTF8(const string& S, int RongCot) {
    int HienThi = DoRongHienThi(S);
    if (HienThi >= RongCot) return S;
    return S + string(RongCot - HienThi, ' ');
}

static string CatKhoangTrangDauCuoi(const string& S) {
    size_t Dau = S.find_first_not_of(" \t\r\n");
    if (Dau == string::npos) return "";
    size_t Cuoi = S.find_last_not_of(" \t\r\n");
    return S.substr(Dau, Cuoi - Dau + 1);
}

void NhanVienBanHang::TimKiemThongTinKhachHang() {
    ClearScreen();
    int RongBang = 82;
    VeTieuDeForm("TÌM KIẾM THÔNG TIN KHÁCH HÀNG",
                 "(Nhập ID Khách hàng cần tra cứu, ví dụ: KH_01)",
                 RongBang);

    string MaKhachHang = NhapChuoiForm("ID Khách hàng", "", false, 58, 20);

    string MatKhauKH, HoTenKH;
    if (!DocThongTinTaiKhoan("DataKhachHang", MaKhachHang, MatKhauKH, HoTenKH)) {
        cout << "\n";
        InThongBaoForm("Không tìm thấy khách hàng với ID này!", LOAI_LOI);
        return;
    }

    cout << "\n";
    InDongTrongKhungForm("THÔNG TIN KHÁCH HÀNG", RongBang, "\033[48;5;236m\033[93;1m");
    InTruongDaNhapForm("ID Khách hàng", MaKhachHang, RongBang, 20);
    InTruongDaNhapForm("Họ và tên",     HoTenKH,     RongBang, 20);

    struct HoaDonKhachHang {
        string MaHD;
        string NgayLap;
        string MaNV;
        string SoLuongStr;
        double TongTien = 0;
        vector<string> DsSanPham;
    };

    vector<HoaDonKhachHang> LichSuHoaDon;
    string ThuMucHoaDon = "DataHoaDon";

    if (fs::exists(ThuMucHoaDon) && fs::is_directory(ThuMucHoaDon)) {
        for (const auto& Entry : fs::directory_iterator(ThuMucHoaDon)) {
            if (!Entry.is_regular_file()) continue;

            ifstream FileDoc(Entry.path());
            if (!FileDoc.is_open()) continue;

            HoaDonKhachHang Hd;
            Hd.MaHD = "(không rõ)";
            Hd.NgayLap = "(không rõ)";
            Hd.MaNV = "(không rõ)";
            string MaKHTrongFile = "", TongTienStr = "0";

            string Dong;
            while (getline(FileDoc, Dong)) {
                if (Dong.rfind("Ma Hoa Don:", 0) == 0) {
                    Hd.MaHD = CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1));
                } else if (Dong.rfind("Ma Khach Hang:", 0) == 0) {
                    MaKHTrongFile = CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1));
                } else if (Dong.rfind("Ma Nhan Vien:", 0) == 0) {
                    Hd.MaNV = CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1));
                } else if (Dong.rfind("Ngay Lap:", 0) == 0) {
                    Hd.NgayLap = CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1));
                } else if (Dong.rfind("So Luong:", 0) == 0) {
                    Hd.SoLuongStr = CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1));
                } else if (Dong.rfind("Tong Tien:", 0) == 0) {
                    TongTienStr = CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1));
                } else if (Dong.rfind("San Pham:", 0) == 0) {
                    Hd.DsSanPham.push_back(CatKhoangTrangDauCuoi(Dong.substr(Dong.find(":") + 1)));
                }
            }
            FileDoc.close();

            if (MaKHTrongFile == MaKhachHang) {
                try { Hd.TongTien = stod(TongTienStr); } catch (...) { Hd.TongTien = 0; }
                if (Hd.SoLuongStr.empty()) {
                    Hd.SoLuongStr = Hd.DsSanPham.empty() ? "1" : to_string(Hd.DsSanPham.size());
                }
                LichSuHoaDon.push_back(Hd);
            }
        }
    }

    struct SanPhamDaMua {
        string TenMatHang;
        string SoSeri;
        double GiaBan;
    };
    vector<ThongTinMatHang> TatCaKho = DocToanBoKhoHang();
    vector<SanPhamDaMua> SpDaMuaTrongKho;
    for (const auto& Mh : TatCaKho) {
        if (Mh.DaBan && CatKhoangTrangDauCuoi(Mh.MaKhachHangDaMua) == MaKhachHang) {
            SpDaMuaTrongKho.push_back({ Mh.TenMatHang, Mh.SoSeri, Mh.GiaBan });
        }
        for (const auto& Ls : Mh.LichSuBan) {
            if (CatKhoangTrangDauCuoi(Ls.MaKhachHang) == MaKhachHang) {
                SpDaMuaTrongKho.push_back({ Mh.TenMatHang, Mh.SoSeri, Ls.GiaBan });
            }
        }
    }

    cout << "\n";
    InDongTrongKhungForm("LỊCH SỬ MUA HÀNG CỦA KHÁCH HÀNG", RongBang, "\033[48;5;236m\033[93;1m");

    if (LichSuHoaDon.empty() && SpDaMuaTrongKho.empty()) {
        cout << "\n";
        InThongBaoForm("Chưa có lịch sử mua hàng", LOAI_GHI_CHU);
        return;
    }

    int LeTrai = TinhLeTraiCanGiua(RongBang);
    string KhoangLe(LeTrai, ' ');

    double TongChiTieu = 0;
    bool CoChiTietSanPhamTrongHD = false;

    if (!LichSuHoaDon.empty()) {
        string TieuDeCot = "  " + CanTraiUTF8("Mã Hóa đơn", 15)
                         + CanTraiUTF8("Ngày mua", 15)
                         + CanTraiUTF8("Nhân viên bán", 16)
                         + CanTraiUTF8("Số lượng", 12)
                         + CanTraiUTF8("Tổng tiền (Triệu VNĐ)", 22);
        cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

        int Stt = 0;
        for (const auto& Hd : LichSuHoaDon) {
            Stt++;
            TongChiTieu += Hd.TongTien;
            const char* MauNen = (Stt % 2 == 1) ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
            string DongIn = "  " + CanTraiUTF8(Hd.MaHD, 15)
                          + CanTraiUTF8(Hd.NgayLap, 15)
                          + CanTraiUTF8(Hd.MaNV, 16)
                          + CanTraiUTF8(Hd.SoLuongStr, 12)
                          + CanTraiUTF8(DinhDangTien(Hd.TongTien), 22);
            cout << KhoangLe << MauNen << CanTraiUTF8(DongIn, RongBang) << "\033[0m\n";

            for (const string& Sp : Hd.DsSanPham) {
                CoChiTietSanPhamTrongHD = true;
                InDongTrongKhungForm("   • Sản phẩm: " + Sp, RongBang, "\033[48;5;236m\033[92m");
            }
        }
    }

    if (!CoChiTietSanPhamTrongHD && !SpDaMuaTrongKho.empty()) {
        cout << "\n";
        InDongTrongKhungForm("DANH SÁCH SẢN PHẨM ĐÃ MUA", RongBang, "\033[48;5;236m\033[93;1m");
        for (const auto& Sp : SpDaMuaTrongKho) {
            InDongTrongKhungForm("  • " + Sp.TenMatHang + "  |  Số Seri: " + Sp.SoSeri
                                 + "  |  Thành tiền: " + DinhDangTien(Sp.GiaBan) + " Triệu VNĐ",
                                 RongBang, "\033[48;5;236m\033[92m");
        }
    }

    cout << "\n";
    InTruongDaNhapForm("Tổng số hóa đơn", to_string(LichSuHoaDon.size()) + " hóa đơn", RongBang, 20);
    InTruongDaNhapForm("Tổng thành tiền", DinhDangTien(TongChiTieu) + " Triệu VNĐ", RongBang, 20);
}

void NhanVienBanHang::LapHoaDonBanHang() {
    ClearScreen();
    VeTieuDeForm("LẬP HÓA ĐƠN BÁN HÀNG",
                 "(Nhập thông tin khách hàng và Số Seri từng sản phẩm)",
                 62);

    string MaHoaDon;
    string Loi = "";
    while (true) {
        MaHoaDon = NhapChuoiForm("Nhập Mã hóa đơn", Loi, false, 62, 24);
        if (fs::exists("DataHoaDon/HD_" + MaHoaDon + ".txt")) {
            XoaDongTruocForm(1);
            Loi = "Mã hóa đơn này đã tồn tại! Vui lòng nhập mã khác.";
            continue;
        }
        break;
    }

    string MaKhachHang;
    Loi = "";
    while (true) {
        MaKhachHang = NhapChuoiForm("Nhập Mã khách hàng", Loi, false, 62, 24);
        if (!fs::exists("DataKhachHang/" + MaKhachHang + ".txt")) {
            XoaDongTruocForm(1);
            Loi = "Không tồn tại thông tin khách hàng này! Vui lòng nhập lại.";
            continue;
        }
        break;
    }

    double TongTien = 0;
    double TongDoanhThu = 0;
    string SoSeri;
    set<string> DaThemSoSeri;
    vector<string> DsSanPhamMua;

    cout << "\n";
    InDongTrongKhungForm("NHẬP SỐ SERI MẶT HÀNG (Nhập 0 để kết thúc và chốt đơn)",
                         62, "\033[48;5;236m\033[93;1m");

    string LoiSeri = "";
    do {
        SoSeri = NhapChuoiForm("Số Seri", LoiSeri, false, 62, 24);
        LoiSeri = "";

        if (SoSeri == "0") break;

        if (DaThemSoSeri.count(SoSeri) > 0) {
            XoaDongTruocForm(1);
            LoiSeri = "Số seri này đã được thêm vào hóa đơn rồi!";
            continue;
        }

        string TenMatHang;
        double GiaNhap, GiaBan;
        bool DaBanRoi;

        if (TimMatHangTheoSoSeri(SoSeri, TenMatHang, GiaNhap, GiaBan, DaBanRoi)) {
            if (DaBanRoi) {
                XoaDongTruocForm(1);
                LoiSeri = "Sản phẩm (Seri: " + SoSeri + ") đã được bán rồi!";
                continue;
            }

            TongTien += GiaBan;
            TongDoanhThu += (GiaBan - GiaNhap);
            DaThemSoSeri.insert(SoSeri);
            DsSanPhamMua.push_back(TenMatHang + " (Seri: " + SoSeri + ") - " + DinhDangTien(GiaBan) + " Triệu VNĐ");

            InDongTrongKhungForm("+ Đã thêm: " + TenMatHang + " | Giá: " + DinhDangTien(GiaBan) + " Triệu VNĐ",
                                 62, "\033[48;5;236m\033[92m");
        } else {
            XoaDongTruocForm(1);
            LoiSeri = "Không tồn tại số seri '" + SoSeri + "' trong kho!";
        }

    } while (SoSeri != "0");

    if (TongTien <= 0) {
        cout << "\n";
        InThongBaoForm("Hóa đơn chưa có mặt hàng nào, hủy lập hóa đơn!", LOAI_LOI);
        return;
    }

    cout << "\n";
    string NgayLap = NhapChuoiForm("Ngày lập (trống = hôm nay)", "", true, 62, 24);
    if (NgayLap.empty()) {
        NgayLap = LayNgayHeThong();
    }

    HoaDon HoaDonMoi(MaHoaDon, MaKhachHang, GetID(), NgayLap, TongTien, TongDoanhThu, DsSanPhamMua);
    HoaDonMoi.LuuFile();

    for (const string& Seri : DaThemSoSeri) {
        DanhDauMatHangDaBan(Seri, MaKhachHang);
    }

    cout << "\n";
    InTruongDaNhapForm("Tổng tiền hóa đơn", DinhDangTien(TongTien) + " Triệu VNĐ", 62, 24);
}

void NhanVienBanHang::TuVanBanHang() {
    ::TuVanBanHang();
}

void NhanVienBanHang::HienThiMenu() {
    int LuaChon;
    do {
        const vector<string> CacMuc = {
            "Tạo tài khoản Khách hàng",
            "Tìm kiếm thông tin Khách hàng",
            "Lập hóa đơn bán hàng",
            "Xuất danh sách kho hàng",
            "Tư vấn bán hàng (theo ngân sách khách)",
            "Xem thông tin cá nhân",
            "Đổi mật khẩu",
            "Đăng xuất"
        };
        int ChiSo = ChonMenu("MENU NHÂN VIÊN BÁN HÀNG (" + GetID() + ")", CacMuc);
        LuaChon = (ChiSo == static_cast<int>(CacMuc.size()) - 1) ? 0 : ChiSo + 1;

        try {
            switch (LuaChon) {
                case 1:
                    TaoAccount("NV");
                    PauseScreen();
                    break;
                case 2:
                    TimKiemThongTinKhachHang();
                    PauseScreen();
                    break;
                case 3:
                    LapHoaDonBanHang();
                    PauseScreen();
                    break;
                case 4:
                    XuatDanhSachKhoHang(false);
                    PauseScreen();
                    break;
                case 5:
                    TuVanBanHang();
                    PauseScreen();
                    break;
                case 6:
                    XemThongTinCaNhan();
                    PauseScreen();
                    break;
                case 7:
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
