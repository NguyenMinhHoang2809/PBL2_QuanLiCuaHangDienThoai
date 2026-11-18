#include "Account.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <filesystem>

using namespace std;
namespace fs = filesystem;

static void XoaKyTuCuoiDong(string& S) {
    while (!S.empty() && (S.back() == '\r' || S.back() == '\n')) {
        S.pop_back();
    }
}

bool DocThongTinTaiKhoan(const string& ThuMuc, const string& Id,
                         string& MatKhauRa, string& HoTenRa) {
    string TenFile = ThuMuc + "/" + Id + ".txt";
    if (!fs::exists(TenFile)) return false;

    ifstream File(TenFile);
    if (!File.is_open()) return false;

    string IdTrongFile;
    getline(File, IdTrongFile);
    getline(File, MatKhauRa);
    if (!getline(File, HoTenRa)) {
        HoTenRa = "";
    }
    File.close();

    XoaKyTuCuoiDong(MatKhauRa);
    XoaKyTuCuoiDong(HoTenRa);

    size_t Dau = HoTenRa.find_first_not_of(" \t");
    if (Dau == string::npos) {
        HoTenRa = "(Chưa cập nhật)";
    } else {
        size_t Cuoi = HoTenRa.find_last_not_of(" \t");
        HoTenRa = HoTenRa.substr(Dau, Cuoi - Dau + 1);
    }
    return true;
}

string LayHoTenTaiKhoan(const string& ThuMuc, const string& Id) {
    string Mk, HoTen;
    if (DocThongTinTaiKhoan(ThuMuc, Id, Mk, HoTen)) {
        return HoTen;
    }
    return "(Chưa cập nhật)";
}

void TaoAccount(string VaiTroNguoiTao) {
    ClearScreen();
    string GhiChu = (VaiTroNguoiTao == "NV")
        ? "(Nhân viên tạo tài khoản Khách hàng - bắt đầu bằng KH_)"
        : "(Định dạng ID: QL_... hoặc NV_...)";
    VeTieuDeForm("TẠO TÀI KHOẢN", GhiChu, 56);

    if (VaiTroNguoiTao == "KH") {
        InThongBaoForm("Khách hàng không có quyền tạo tài khoản!", LOAI_LOI);
        return;
    }

    string ID, HoTen, MatKhau, ThuMuc;
    ID = NhapChuoiForm("Nhập ID", "", false, 56, 16);

    string TienTo = (ID.size() >= 3) ? ID.substr(0, 3) : "";

    if (VaiTroNguoiTao == "QL") {
        if (TienTo == "QL_") {
            ThuMuc = "DataQuanLi";
        } else if (TienTo == "NV_") {
            ThuMuc = "DataNhanVien";
        } else if (TienTo == "KH_") {
            cout << "\n";
            InThongBaoForm("ID không hợp lệ! Chủ cửa hàng chỉ được tạo tài khoản QL_... hoặc NV_...", LOAI_LOI);
            return;
        } else {
            cout << "\n";
            InThongBaoForm("ID không hợp lệ! (phải bắt đầu bằng QL_ hoặc NV_)", LOAI_LOI);
            return;
        }
    } else if (VaiTroNguoiTao == "NV") {
        if (TienTo == "KH_") {
            ThuMuc = "DataKhachHang";
        } else {
            cout << "\n";
            InThongBaoForm("Nhân viên chỉ được tạo tài khoản Khách hàng (bắt đầu bằng KH_)!", LOAI_LOI);
            return;
        }
    } else {
        cout << "\n";
        InThongBaoForm("Vai trò không hợp lệ!", LOAI_LOI);
        return;
    }

    fs::create_directories(ThuMuc);
    string TenFile = ThuMuc + "/" + ID + ".txt";

    bool LaKhoiPhucTaiKhoanDaXoa = false;
    if (fs::exists(TenFile)) {
        string MkHienTai, HoTenHienTai;
        if (DocThongTinTaiKhoan(ThuMuc, ID, MkHienTai, HoTenHienTai)
            && MkHienTai == MAT_KHAU_DA_XOA) {
            LaKhoiPhucTaiKhoanDaXoa = true;
        } else {
            cout << "\n";
            InThongBaoForm("ID này đã tồn tại!", LOAI_LOI);
            return;
        }
    }

    HoTen = NhapChuoiForm("Họ và tên", "", false, 56, 16);

    string LoiMatKhau = "";
    while (true) {
        MatKhau = NhapChuoiForm("Mật khẩu", LoiMatKhau, false, 56, 16);
        if (MatKhau == MAT_KHAU_DA_XOA) {
            XoaDongTruocForm(1);
            LoiMatKhau = "Mật khẩu này không hợp lệ, vui lòng chọn mật khẩu khác!";
            continue;
        }
        break;
    }

    ofstream File(TenFile, ios::trunc);
    File << ID << "\n" << MatKhau << "\n" << HoTen << "\n";
    File.close();

    cout << "\n";
    if (LaKhoiPhucTaiKhoanDaXoa) {
        InThongBaoForm("Đã tạo lại (khôi phục) tài khoản thành công!", LOAI_THANH_CONG);
    } else {
        InThongBaoForm("Đã tạo tài khoản thành công!", LOAI_THANH_CONG);
    }
}

static string DangNhapNoiBo(string& IdOut) {
    string ID, ThuMuc, VaiTro, ThongBaoLoi;

    while (true) {
        ClearScreen();
        VeTieuDeForm("ĐĂNG NHẬP",
                     "(ESC hoặc nút Quay lại để trở về | Để trống mật khẩu để đổi ID)",
                     56);

        if (ID.empty()) {
            ID = NhapChuoiForm("ID", ThongBaoLoi, true, 56, 16);
            ThongBaoLoi = "";

            if (ID.empty()) {
                ThongBaoLoi = "Vui lòng nhập ID!";
                continue;
            }

            string TienTo = (ID.size() >= 3) ? ID.substr(0, 3) : "";
            if (TienTo == "KH_")      { ThuMuc = "DataKhachHang"; VaiTro = "KH"; }
            else if (TienTo == "NV_") { ThuMuc = "DataNhanVien";  VaiTro = "NV"; }
            else if (TienTo == "QL_") { ThuMuc = "DataQuanLi";    VaiTro = "QL"; }
            else {
                ThongBaoLoi = "ID không hợp lệ! (phải bắt đầu bằng QL_, NV_ hoặc KH_)";
                ID = "";
                continue;
            }

            if (!fs::exists(ThuMuc + "/" + ID + ".txt")) {
                ThongBaoLoi = "Tài khoản không tồn tại!";
                ID = "";
                continue;
            }

            string MkKiemTra, HoTenKiemTra;
            if (DocThongTinTaiKhoan(ThuMuc, ID, MkKiemTra, HoTenKiemTra)
                && MkKiemTra == MAT_KHAU_DA_XOA) {
                ThongBaoLoi = "Tài khoản này đã bị vô hiệu hóa!";
                ID = "";
                continue;
            }
        } else {
            InTruongDaNhapForm("ID", ID, 56, 16);
        }

        string MatKhau = NhapChuoiForm("Mật khẩu", ThongBaoLoi, true, 56, 16);
        ThongBaoLoi = "";

        if (MatKhau.empty()) {
            ID = "";
            continue;
        }

        string MkTrongFile, HoTenTrongFile;
        if (!DocThongTinTaiKhoan(ThuMuc, ID, MkTrongFile, HoTenTrongFile)) {
            ThongBaoLoi = "Không thể đọc dữ liệu tài khoản!";
            ID = "";
            continue;
        }

        if (MkTrongFile == MAT_KHAU_DA_XOA) {
            ThongBaoLoi = "Tài khoản này đã bị vô hiệu hóa!";
            ID = "";
            continue;
        }

        if (MkTrongFile != MatKhau) {
            ThongBaoLoi = "Sai mật khẩu! Vui lòng nhập lại.";
            continue;
        }

        IdOut = ID;
        return VaiTro;
    }
}

string DangNhap(string& IdOut) {
    try {
        return DangNhapNoiBo(IdOut);
    } catch (const HuyThaoTac&) {
        return "";
    }
}
