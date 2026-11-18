#include "Nguoi.h"
#include "Account.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>

using namespace std;

Nguoi::Nguoi() : ID(""), MatKhau(""), HoTen("") {}

Nguoi::Nguoi(const string& Id, const string& Mk, const string& Ten)
    : ID(Id), MatKhau(Mk), HoTen(Ten) {}

Nguoi::~Nguoi() {}

string Nguoi::GetID() {
    return ID;
}

string Nguoi::GetMatKhau() {
    return MatKhau;
}

string Nguoi::GetHoTen() {
    return HoTen;
}

void Nguoi::SetID(const string& Id) {
    ID = Id;
}

void Nguoi::SetMatKhau(const string& Mk) {
    MatKhau = Mk;
}

void Nguoi::SetHoTen(const string& Ten) {
    HoTen = Ten;
}

void Nguoi::XemThongTinCaNhan() {
    ClearScreen();
    VeTieuDeForm("THÔNG TIN CÁ NHÂN", "", 58);

    string Mk, Ten;
    if (DocThongTinTaiKhoan(LayThuMucDuLieu(), ID, Mk, Ten)) {
        HoTen = Ten;
    }

    InTruongDaNhapForm("ID",        ID,             58, 16);
    InTruongDaNhapForm("Họ và tên", HoTen.empty() ? "(Chưa cập nhật)" : HoTen, 58, 16);
    InTruongDaNhapForm("Vai trò",   LayTenVaiTro(), 58, 16);
}

void Nguoi::DoiMatKhau() {
    ClearScreen();
    VeTieuDeForm("ĐỔI MẬT KHẨU", "(Tài khoản: " + ID + ")", 58);

    const string ThuMuc = LayThuMucDuLieu();
    string MkTrongFile, TenTrongFile;
    if (!DocThongTinTaiKhoan(ThuMuc, ID, MkTrongFile, TenTrongFile)) {
        InThongBaoForm("Không thể đọc dữ liệu tài khoản!", LOAI_LOI);
        return;
    }

    string Loi = "";
    while (true) {
        string MkHienTai = NhapChuoiForm("Mật khẩu hiện tại", Loi, false, 58, 22);
        if (MkHienTai != MkTrongFile) {
            XoaDongTruocForm(1);
            Loi = "Mật khẩu hiện tại không đúng!";
            continue;
        }
        break;
    }

    string MkMoi;
    Loi = "";
    while (true) {
        MkMoi = NhapChuoiForm("Mật khẩu mới", Loi, false, 58, 22);
        if (MkMoi == MAT_KHAU_DA_XOA) {
            XoaDongTruocForm(1);
            Loi = "Mật khẩu này không hợp lệ, vui lòng chọn mật khẩu khác!";
            continue;
        }
        if (MkMoi == MkTrongFile) {
            XoaDongTruocForm(1);
            Loi = "Mật khẩu mới phải khác mật khẩu hiện tại!";
            continue;
        }
        break;
    }

    Loi = "";
    while (true) {
        string MkXacNhan = NhapChuoiForm("Nhập lại mật khẩu mới", Loi, false, 58, 22);
        if (MkXacNhan != MkMoi) {
            XoaDongTruocForm(1);
            Loi = "Mật khẩu xác nhận không khớp!";
            continue;
        }
        break;
    }

    ofstream File(ThuMuc + "/" + ID + ".txt", ios::trunc);
    if (!File.is_open()) {
        cout << "\n";
        InThongBaoForm("Không thể cập nhật tài khoản!", LOAI_LOI);
        return;
    }
    File << ID << "\n" << MkMoi << "\n";
    if (!TenTrongFile.empty() && TenTrongFile != "(Chưa cập nhật)") {
        File << TenTrongFile << "\n";
    }
    File.close();

    MatKhau = MkMoi;
    cout << "\n";
    InThongBaoForm("Đổi mật khẩu thành công!", LOAI_THANH_CONG);
}
