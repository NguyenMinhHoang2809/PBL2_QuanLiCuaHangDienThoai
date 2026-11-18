#include "ChuCuaHang.h"
#include "NhapHangHoa.h"
#include "Account.h"
#include "TienIch.h"
#include "KhoHang.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <map>
#include <sstream>
#include <vector>

using namespace std;
namespace fs = filesystem;

ChuCuaHang::ChuCuaHang() : Nguoi() {}

ChuCuaHang::ChuCuaHang(string Id, string Mk, string HoTen) : Nguoi(Id, Mk, HoTen) {}

ChuCuaHang::~ChuCuaHang() {}

string ChuCuaHang::LayThuMucDuLieu() { return "DataQuanLi"; }
string ChuCuaHang::LayTenVaiTro()    { return "Chủ cửa hàng"; }

static string CanTraiUTF8(const string& S, int RongCot) {
    int HienThi = DoRongHienThi(S);
    if (HienThi >= RongCot) return S;
    return S + string(RongCot - HienThi, ' ');
}

static bool PhanTichNgay(const string& NgayLap, int& Ngay, int& Thang, int& Nam) {
    size_t ViTriDau = NgayLap.find('-');
    if (ViTriDau == string::npos) return false;

    size_t ViTriHai = NgayLap.find('-', ViTriDau + 1);
    if (ViTriHai == string::npos) return false;

    try {
        Ngay = stoi(NgayLap.substr(0, ViTriDau));
        Thang = stoi(NgayLap.substr(ViTriDau + 1, ViTriHai - ViTriDau - 1));
        Nam = stoi(NgayLap.substr(ViTriHai + 1));
    } catch (...) {
        return false;
    }
    return true;
}

struct ThongTinHoaDon {
    string MaHD, MaKH, MaNV, NgayLap;
    string TongTienStr, DoanhThuStr;
    double TongTien = 0;
    double DoanhThu = 0;
};

static string BoKhoangTrangDau(const string& S) {
    size_t Vt = S.find_first_not_of(" \t");
    return (Vt == string::npos) ? "" : S.substr(Vt);
}

static bool DocHoaDon(const fs::path& DuongDan, ThongTinHoaDon& Hd) {
    ifstream FileDoc(DuongDan);
    if (!FileDoc.is_open()) return false;

    string Dong;
    while (getline(FileDoc, Dong)) {
        size_t ViTriHaiCham = Dong.find(":");
        if (ViTriHaiCham == string::npos) continue;
        string GiaTri = BoKhoangTrangDau(Dong.substr(ViTriHaiCham + 1));

        if (Dong.rfind("Ma Hoa Don:", 0) == 0)          Hd.MaHD = GiaTri;
        else if (Dong.rfind("Ma Khach Hang:", 0) == 0)  Hd.MaKH = GiaTri;
        else if (Dong.rfind("Ma Nhan Vien:", 0) == 0)   Hd.MaNV = GiaTri;
        else if (Dong.rfind("Ngay Lap:", 0) == 0)       Hd.NgayLap = GiaTri;
        else if (Dong.rfind("Tong Tien:", 0) == 0)      Hd.TongTienStr = GiaTri;
        else if (Dong.rfind("Doanh Thu:", 0) == 0)      Hd.DoanhThuStr = GiaTri;
    }
    FileDoc.close();

    try { if (!Hd.TongTienStr.empty()) Hd.TongTien = stod(Hd.TongTienStr); } catch (...) { Hd.TongTien = 0; }
    try { if (!Hd.DoanhThuStr.empty()) Hd.DoanhThu = stod(Hd.DoanhThuStr); } catch (...) { Hd.DoanhThu = 0; }
    return true;
}

static bool KhopThoiGian(const string& NgayLap, int LocTheo, int NgayLoc, int ThangLoc, int NamLoc) {
    if (LocTheo != 1 && LocTheo != 2 && LocTheo != 3) return true;

    int Ngay, Thang, Nam;
    if (!PhanTichNgay(NgayLap, Ngay, Thang, Nam)) return false;

    if (LocTheo == 1) return Ngay == NgayLoc && Thang == ThangLoc && Nam == NamLoc;
    if (LocTheo == 2) return Thang == ThangLoc && Nam == NamLoc;
    return Nam == NamLoc;
}

static int NhapSoTrongKhoang(const string& ThongBao, int NhoNhat, int LonNhat) {
    string Loi = "";
    while (true) {
        string Chuoi = NhapChuoiForm(ThongBao, Loi, false, 58, 22);
        try {
            size_t ViTri = 0;
            int GiaTri = stoi(Chuoi, &ViTri);
            if (ViTri == Chuoi.size()) {
                if (GiaTri >= NhoNhat && GiaTri <= LonNhat) return GiaTri;
                XoaDongTruocForm(1);
                Loi = "Giá trị phải nằm trong khoảng " + to_string(NhoNhat) + " - " + to_string(LonNhat) + "!";
                continue;
            }
        } catch (...) {}

        XoaDongTruocForm(1);
        Loi = "Dữ liệu không hợp lệ! Vui lòng nhập số nguyên.";
    }
}

void ChuCuaHang::NhapHangHoaMoi() {
    TaoMatHang();
}

void ChuCuaHang::NhapHangLoatTuFile() {
    ::NhapHangLoatTuFile();
}

void ChuCuaHang::TimKiemThongTinNhanVien() {
    ClearScreen();
    VeTieuDeForm("TÌM KIẾM THÔNG TIN NHÂN VIÊN",
                 "(Nhập ID Nhân viên cần tra cứu, ví dụ: NV_01)",
                 58);

    string MaNhanVien = NhapChuoiForm("ID Nhân viên", "", false, 58, 20);

    string MatKhauNV, HoTenNV;
    if (!DocThongTinTaiKhoan("DataNhanVien", MaNhanVien, MatKhauNV, HoTenNV)) {
        cout << "\n";
        InThongBaoForm("Không tìm thấy nhân viên với ID này!", LOAI_LOI);
        return;
    }

    cout << "\n";
    InDongTrongKhungForm("THÔNG TIN NHÂN VIÊN", 58, "\033[48;5;236m\033[93;1m");
    InTruongDaNhapForm("ID Nhân viên", MaNhanVien, 58, 20);
    InTruongDaNhapForm("Họ và tên",    HoTenNV,    58, 20);
    InTruongDaNhapForm("Trạng thái",   (MatKhauNV == MAT_KHAU_DA_XOA) ? "Đã bị vô hiệu hóa" : "Đang hoạt động", 58, 20);
}

void ChuCuaHang::XemDoanhThuNhanVien() {
    ClearScreen();
    VeTieuDeForm("DOANH THU & HÓA ĐƠN THEO NHÂN VIÊN",
                 "(Nhập Mã nhân viên cần tra cứu, ví dụ: NV_01)",
                 58);

    string MaNhanVien;
    string Loi = "";
    while (true) {
        MaNhanVien = NhapChuoiForm("Nhập Mã nhân viên", Loi, false, 58, 22);
        if (!fs::exists("DataNhanVien/" + MaNhanVien + ".txt")) {
            XoaDongTruocForm(1);
            Loi = "Không tồn tại tài khoản Nhân viên này! Vui lòng nhập lại.";
            continue;
        }
        break;
    }

    const vector<string> CacMucLoc = {
        "Ngày cụ thể (dd-mm-yyyy)",
        "Tháng (mm-yyyy)",
        "Năm (yyyy)",
        "Tất cả (không lọc thời gian)",
        "Quay lại"
    };
    int ChiSoLoc = ChonMenu("LỌC BÁO CÁO CỦA " + MaNhanVien + " THEO", CacMucLoc);
    if (ChiSoLoc == static_cast<int>(CacMucLoc.size()) - 1) throw HuyThaoTac();
    int LocTheo = ChiSoLoc + 1;

    ClearScreen();
    string HoTenNV = LayHoTenTaiKhoan("DataNhanVien", MaNhanVien);
    VeTieuDeForm("HÓA ĐƠN CỦA NHÂN VIÊN " + MaNhanVien,
                 "Họ và tên: " + HoTenNV,
                 78);

    int NgayLoc = 0, ThangLoc = 0, NamLoc = 0;
    if (LocTheo == 1) {
        NgayLoc  = NhapSoTrongKhoang("Nhập ngày (dd)", 1, 31);
        ThangLoc = NhapSoTrongKhoang("Nhập tháng (mm)", 1, 12);
        NamLoc   = NhapSoTrongKhoang("Nhập năm (yyyy)", 1900, 9999);
        cout << "\n";
    } else if (LocTheo == 2) {
        ThangLoc = NhapSoTrongKhoang("Nhập tháng (mm)", 1, 12);
        NamLoc   = NhapSoTrongKhoang("Nhập năm (yyyy)", 1900, 9999);
        cout << "\n";
    } else if (LocTheo == 3) {
        NamLoc   = NhapSoTrongKhoang("Nhập năm (yyyy)", 1900, 9999);
        cout << "\n";
    }

    string ThuMucHoaDon = "DataHoaDon";
    double TongDoanhThu = 0;
    double TongDoanhSo = 0;
    int SoLuongHoaDon = 0;

    int RongBang = 78;
    int LeTrai = TinhLeTraiCanGiua(RongBang);
    string KhoangLe(LeTrai, ' ');

    string TieuDeCot = "  " + CanTraiUTF8("Mã HĐ", 12)
                     + CanTraiUTF8("Khách hàng", 14)
                     + CanTraiUTF8("Ngày lập", 14)
                     + CanTraiUTF8("Tổng tiền (Triệu VNĐ)", 18)
                     + CanTraiUTF8("Doanh thu (Triệu VNĐ)", 18);
    cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

    if (fs::exists(ThuMucHoaDon) && fs::is_directory(ThuMucHoaDon)) {
        for (const auto& Entry : fs::directory_iterator(ThuMucHoaDon)) {
            if (!Entry.is_regular_file()) continue;

            ThongTinHoaDon Hd;
            if (!DocHoaDon(Entry.path(), Hd)) continue;
            if (Hd.MaNV != MaNhanVien) continue;
            if (!KhopThoiGian(Hd.NgayLap, LocTheo, NgayLoc, ThangLoc, NamLoc)) continue;

            SoLuongHoaDon++;
            const char* MauNen = (SoLuongHoaDon % 2 == 1) ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
            string Dong = "  " + CanTraiUTF8(Hd.MaHD, 12)
                        + CanTraiUTF8(Hd.MaKH, 14)
                        + CanTraiUTF8(Hd.NgayLap, 14)
                        + CanTraiUTF8(DinhDangTien(Hd.TongTien), 18)
                        + CanTraiUTF8(DinhDangTien(Hd.DoanhThu), 18);
            cout << KhoangLe << MauNen << CanTraiUTF8(Dong, RongBang) << "\033[0m\n";

            TongDoanhSo += Hd.TongTien;
            TongDoanhThu += Hd.DoanhThu;
        }
    }

    if (SoLuongHoaDon == 0) {
        cout << "\n";
        InThongBaoForm("Không tìm thấy hóa đơn nào phù hợp.", LOAI_GHI_CHU);
        return;
    }

    cout << "\n";
    InTruongDaNhapForm("Số lượng hóa đơn", to_string(SoLuongHoaDon) + " hóa đơn", 78, 22);
    InTruongDaNhapForm("Tổng doanh số",    DinhDangTien(TongDoanhSo) + " Triệu VNĐ (tổng Giá bán)", 78, 22);
    InTruongDaNhapForm("Tổng doanh thu",   DinhDangTien(TongDoanhThu) + " Triệu VNĐ (tổng Giá bán - Giá nhập)", 78, 22);
}

void ChuCuaHang::XemDoanhThuTatCaNhanVien(bool TheoNgay) {
    ClearScreen();
    VeTieuDeForm(TheoNgay ? "DOANH THU TẤT CẢ NHÂN VIÊN THEO NGÀY"
                          : "DOANH THU TẤT CẢ NHÂN VIÊN THEO THÁNG",
                 "(Nhập thời gian cần thống kê doanh thu)",
                 72);

    int NgayLoc = 0;
    if (TheoNgay) NgayLoc = NhapSoTrongKhoang("Nhập ngày (dd)", 1, 31);
    int ThangLoc = NhapSoTrongKhoang("Nhập tháng (mm)", 1, 12);
    int NamLoc   = NhapSoTrongKhoang("Nhập năm (yyyy)", 1900, 9999);
    int LocTheo  = TheoNgay ? 1 : 2;

    struct TongKetNhanVien {
        int SoHoaDon = 0;
        double DoanhSo = 0;
        double DoanhThu = 0;
    };
    map<string, TongKetNhanVien> BangTongKet;

    string ThuMucNhanVien = "DataNhanVien";
    if (fs::exists(ThuMucNhanVien) && fs::is_directory(ThuMucNhanVien)) {
        for (const auto& Entry : fs::directory_iterator(ThuMucNhanVien)) {
            if (!Entry.is_regular_file() || Entry.path().extension() != ".txt") continue;
            BangTongKet[Entry.path().stem().string()];
        }
    }

    string ThuMucHoaDon = "DataHoaDon";
    if (fs::exists(ThuMucHoaDon) && fs::is_directory(ThuMucHoaDon)) {
        for (const auto& Entry : fs::directory_iterator(ThuMucHoaDon)) {
            if (!Entry.is_regular_file()) continue;

            ThongTinHoaDon Hd;
            if (!DocHoaDon(Entry.path(), Hd)) continue;
            if (Hd.MaNV.empty()) continue;
            if (!KhopThoiGian(Hd.NgayLap, LocTheo, NgayLoc, ThangLoc, NamLoc)) continue;

            TongKetNhanVien& Tk = BangTongKet[Hd.MaNV];
            Tk.SoHoaDon++;
            Tk.DoanhSo += Hd.TongTien;
            Tk.DoanhThu += Hd.DoanhThu;
        }
    }

    ostringstream KyBaoCao;
    KyBaoCao << setfill('0');
    if (TheoNgay) KyBaoCao << setw(2) << NgayLoc << "-";
    KyBaoCao << setw(2) << ThangLoc << "-" << setw(4) << NamLoc;

    cout << "\n";
    InDongCanGiua(string("KỲ BÁO CÁO: ") + (TheoNgay ? "NGÀY " : "THÁNG ") + KyBaoCao.str(), "\033[93;1m");
    cout << "\n";

    if (BangTongKet.empty()) {
        InThongBaoForm("Chưa có nhân viên / hóa đơn nào trong hệ thống.", LOAI_GHI_CHU);
        return;
    }

    int RongBang = 72;
    int LeTrai = TinhLeTraiCanGiua(RongBang);
    string KhoangLe(LeTrai, ' ');

    string TieuDeCot = "  " + CanTraiUTF8("Mã Nhân viên", 16)
                     + CanTraiUTF8("Số Hóa đơn", 14)
                     + CanTraiUTF8("Doanh số (Triệu VNĐ)", 20)
                     + CanTraiUTF8("Doanh thu (Triệu VNĐ)", 20);
    cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

    int TongSoHoaDon = 0, DemDong = 0;
    double TongDoanhSo = 0, TongDoanhThu = 0;
    for (const auto& Cap : BangTongKet) {
        DemDong++;
        const TongKetNhanVien& Tk = Cap.second;
        const char* MauNen = (DemDong % 2 == 1) ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
        string Dong = "  " + CanTraiUTF8(Cap.first, 16)
                    + CanTraiUTF8(to_string(Tk.SoHoaDon), 14)
                    + CanTraiUTF8(DinhDangTien(Tk.DoanhSo), 20)
                    + CanTraiUTF8(DinhDangTien(Tk.DoanhThu), 20);
        cout << KhoangLe << MauNen << CanTraiUTF8(Dong, RongBang) << "\033[0m\n";

        TongSoHoaDon += Tk.SoHoaDon;
        TongDoanhSo += Tk.DoanhSo;
        TongDoanhThu += Tk.DoanhThu;
    }

    string DongTong = "  " + CanTraiUTF8("TỔNG CỘNG", 16)
                    + CanTraiUTF8(to_string(TongSoHoaDon), 14)
                    + CanTraiUTF8(DinhDangTien(TongDoanhSo), 20)
                    + CanTraiUTF8(DinhDangTien(TongDoanhThu), 20);
    cout << KhoangLe << "\033[48;5;236m\033[92;1m" << CanTraiUTF8(DongTong, RongBang) << "\033[0m\n\n";

    InThongBaoForm("Doanh số = tổng Giá bán  |  Doanh thu = tổng (Giá bán - Giá nhập)", LOAI_GHI_CHU);
    if (TongSoHoaDon == 0) {
        InThongBaoForm("Không có hóa đơn nào được lập trong kỳ này.", LOAI_GHI_CHU);
    }
}

void ChuCuaHang::VoHieuHoaTaiKhoanNhanVien() {
    ClearScreen();
    VeTieuDeForm("VÔ HIỆU HÓA TÀI KHOẢN NHÂN VIÊN",
                 "(Khóa quyền đăng nhập của nhân viên nhưng vẫn giữ lịch sử hóa đơn)",
                 58);

    string MaNhanVien;
    string Loi = "";
    while (true) {
        MaNhanVien = NhapChuoiForm("Mã nhân viên cần khóa", Loi, false, 58, 24);
        if (!fs::exists("DataNhanVien/" + MaNhanVien + ".txt")) {
            XoaDongTruocForm(1);
            Loi = "Không tồn tại tài khoản Nhân viên này! Vui lòng nhập lại.";
            continue;
        }
        break;
    }

    string MatKhauCu, HoTenCu;
    DocThongTinTaiKhoan("DataNhanVien", MaNhanVien, MatKhauCu, HoTenCu);

    string TenFile = "DataNhanVien/" + MaNhanVien + ".txt";
    ofstream File(TenFile, ios::trunc);
    if (!File.is_open()) {
        cout << "\n";
        InThongBaoForm("Không thể cập nhật tài khoản này!", LOAI_LOI);
        return;
    }

    File << MaNhanVien << "\n" << MAT_KHAU_DA_XOA << "\n";
    if (!HoTenCu.empty() && HoTenCu != "(Chưa cập nhật)") {
        File << HoTenCu << "\n";
    }
    File.close();

    cout << "\n";
    InThongBaoForm("Đã vô hiệu hóa tài khoản " + MaNhanVien + " thành công!", LOAI_THANH_CONG);
}

void ChuCuaHang::HienThiMenu() {
    int LuaChon;
    do {
        const vector<string> CacMuc = {
            "Nhập hàng hóa mới (1 thiết bị)",
            "Nhập theo lô hàng trong ngày",
            "Xuất danh sách kho hàng",
            "Tạo tài khoản Nhân viên",
            "Tìm kiếm thông tin Nhân viên",
            "Xem doanh thu / hóa đơn theo Nhân viên",
            "Xem doanh thu tất cả Nhân viên theo Ngày",
            "Xem doanh thu tất cả Nhân viên theo Tháng",
            "Vô hiệu hóa tài khoản Nhân viên",
            "Xem thông tin cá nhân",
            "Đổi mật khẩu",
            "Đăng xuất"
        };
        int ChiSo = ChonMenu("MENU CHỦ CỬA HÀNG (" + GetID() + ")", CacMuc);
        LuaChon = (ChiSo == static_cast<int>(CacMuc.size()) - 1) ? 0 : ChiSo + 1;

        try {
            switch (LuaChon) {
                case 1:
                    NhapHangHoaMoi();
                    PauseScreen();
                    break;
                case 2:
                    NhapHangLoatTuFile();
                    PauseScreen();
                    break;
                case 3:
                    XuatDanhSachKhoHang(true);
                    PauseScreen();
                    break;
                case 4:
                    TaoAccount("QL");
                    PauseScreen();
                    break;
                case 5:
                    TimKiemThongTinNhanVien();
                    PauseScreen();
                    break;
                case 6:
                    XemDoanhThuNhanVien();
                    PauseScreen();
                    break;
                case 7:
                    XemDoanhThuTatCaNhanVien(true);
                    PauseScreen();
                    break;
                case 8:
                    XemDoanhThuTatCaNhanVien(false);
                    PauseScreen();
                    break;
                case 9:
                    VoHieuHoaTaiKhoanNhanVien();
                    PauseScreen();
                    break;
                case 10:
                    XemThongTinCaNhan();
                    PauseScreen();
                    break;
                case 11:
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
