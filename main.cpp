#include <iostream>
#include <filesystem>
#include "Account.h"
#include "NhapHangHoa.h"
#include "Nguoi.h"
#include "ChuCuaHang.h"
#include "NhanVienBanHang.h"
#include "KhachHang.h"
#include "TienIch.h"

using namespace std;
namespace fs = filesystem;

void KhoiTaoTaiKhoanQuanLyDauTien() {
    if (!fs::exists("DataQuanLi") || fs::is_empty("DataQuanLi")) {
        try {
            TaoAccount("QL");
            PauseScreen();
        } catch (const HuyThaoTac&) {
        }
    }
}

Nguoi* TaoNguoiDungTheoVaiTro(const string& VaiTro, const string& Id) {
    if (VaiTro == "QL") return new ChuCuaHang(Id, "", LayHoTenTaiKhoan("DataQuanLi", Id));
    if (VaiTro == "NV") return new NhanVienBanHang(Id, "", LayHoTenTaiKhoan("DataNhanVien", Id));
    if (VaiTro == "KH") return new KhachHang(Id, "", LayHoTenTaiKhoan("DataKhachHang", Id));
    return nullptr;
}

int main() {
    KhoiTaoConsole();

    KhoiTaoTaiKhoanQuanLyDauTien();

    int LuaChon;
    do {
        const vector<string> CacMuc = { "Đăng nhập", "Thoát chương trình" };
        int ChiSo = ChonMenu("HOÀNG CỬU BẢO MOBILE", CacMuc);
        LuaChon = (ChiSo == static_cast<int>(CacMuc.size()) - 1) ? 0 : ChiSo + 1;

        if (LuaChon == 1) {
            string Id;
            string VaiTro = DangNhap(Id);

            if (!VaiTro.empty()) {
                Nguoi* NguoiDungHienTai = TaoNguoiDungTheoVaiTro(VaiTro, Id);

                if (NguoiDungHienTai != nullptr) {
                    NguoiDungHienTai->HienThiMenu();
                    delete NguoiDungHienTai;
                    NguoiDungHienTai = nullptr;
                }
            }
        } else if (LuaChon != 0) {
            InThongBaoForm("Lựa chọn không hợp lệ!", LOAI_LOI);
            PauseScreen();
        }

    } while (LuaChon != 0);

    ClearScreen();
    VeTieuDeForm("HOÀNG CỬU BẢO MOBILE", "Cảm ơn quý khách đã sử dụng chương trình!", 56);
    return 0;
}
