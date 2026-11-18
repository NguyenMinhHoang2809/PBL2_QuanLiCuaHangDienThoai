#include "KhoHang.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <algorithm>

using namespace std;
namespace fs = filesystem;

static string CanTraiUTF8(const string& S, int RongCot) {
    int HienThi = DoRongHienThi(S);
    if (HienThi >= RongCot) return S;
    return S + string(RongCot - HienThi, ' ');
}

vector<ThongTinMatHang> DocToanBoKhoHang() {
    vector<ThongTinMatHang> DanhSach;
    string ThuMucGoc = "DataMatHang";

    if (!fs::exists(ThuMucGoc) || !fs::is_directory(ThuMucGoc)) {
        return DanhSach;
    }

    for (const auto& Entry : fs::recursive_directory_iterator(ThuMucGoc)) {
        if (!Entry.is_regular_file()) continue;
        if (Entry.path().extension() != ".txt") continue;

        ifstream FileDoc(Entry.path());
        if (!FileDoc.is_open()) continue;

        ThongTinMatHang Mh;
        Mh.GiaNhap = 0;
        Mh.GiaBan = 0;
        Mh.DaBan = false;
        Mh.MaKhachHangDaMua = "";

        string Dong, GiaNhapStr = "", GiaBanStr = "";
        while (getline(FileDoc, Dong)) {
            string GiaTri;
            size_t ViTriHai = Dong.find(":");
            if (ViTriHai != string::npos) {
                GiaTri = Dong.substr(ViTriHai + 1);
                size_t Vt = GiaTri.find_first_not_of(" \t");
                GiaTri = (Vt == string::npos) ? "" : GiaTri.substr(Vt);
            }

            if (Dong.rfind("Ten Mat Hang:", 0) == 0)              Mh.TenMatHang = GiaTri;
            else if (Dong.rfind("So Seri:", 0) == 0)              Mh.SoSeri = GiaTri;
            else if (Dong.rfind("Gia Nhap:", 0) == 0)             GiaNhapStr = GiaTri;
            else if (Dong.rfind("Gia Ban:", 0) == 0)              GiaBanStr = GiaTri;
            else if (Dong.rfind("Tinh Trang:", 0) == 0)           Mh.DaBan = (GiaTri == "Da Ban");
            else if (Dong.rfind("Ma Khach Hang Da Mua:", 0) == 0) Mh.MaKhachHangDaMua = GiaTri;
            else if (Dong.rfind("Lich Su Ban:", 0) == 0) {
                LichSuBanMatHang Ls;
                Ls.GiaBan = 0;
                size_t ViTriCham = GiaTri.find(';');
                Ls.MaKhachHang = GiaTri.substr(0, ViTriCham);
                while (!Ls.MaKhachHang.empty() && (Ls.MaKhachHang.back() == ' ' || Ls.MaKhachHang.back() == '\r')) {
                    Ls.MaKhachHang.pop_back();
                }
                if (ViTriCham != string::npos) {
                    try { Ls.GiaBan = stod(GiaTri.substr(ViTriCham + 1)); } catch (...) { Ls.GiaBan = 0; }
                }
                if (!Ls.MaKhachHang.empty()) Mh.LichSuBan.push_back(Ls);
            }
        }
        FileDoc.close();

        try {
            if (!GiaNhapStr.empty()) Mh.GiaNhap = stod(GiaNhapStr);
            if (!GiaBanStr.empty())  Mh.GiaBan = stod(GiaBanStr);
        } catch (...) {
            continue;
        }

        if (Mh.SoSeri.empty()) Mh.SoSeri = Entry.path().stem().string();
        if (Mh.TenMatHang.empty()) Mh.TenMatHang = "(không rõ)";

        DanhSach.push_back(Mh);
    }

    return DanhSach;
}

void XuatDanhSachKhoHang(bool HienGiaNhap) {
    vector<ThongTinMatHang> DanhSach = DocToanBoKhoHang();

    if (DanhSach.empty()) {
        ClearScreen();
        VeTieuDeForm("DANH SÁCH KHO HÀNG");
        InThongBaoForm("Kho hàng hiện đang rỗng!", LOAI_GHI_CHU);
        return;
    }

    const vector<string> CacMuc = {
        "Giá bán TỪ CAO đến THẤP",
        "Giá bán TỪ THẤP đến CAO",
        "Tên mặt hàng (A-Z)",
        "Chỉ xem hàng CHƯA BÁN (giá từ thấp đến cao)",
        "Quay lại"
    };
    int ChiSo = ChonMenu("SẮP XẾP DANH SÁCH KHO HÀNG THEO", CacMuc);
    if (ChiSo == static_cast<int>(CacMuc.size()) - 1) throw HuyThaoTac();
    int KieuSapXep = ChiSo + 1;

    if (KieuSapXep == 4) {
        vector<ThongTinMatHang> ConHang;
        for (const auto& Mh : DanhSach) {
            if (!Mh.DaBan) ConHang.push_back(Mh);
        }
        DanhSach = ConHang;

        if (DanhSach.empty()) {
            ClearScreen();
            VeTieuDeForm("DANH SÁCH KHO HÀNG");
            InThongBaoForm("Không còn mặt hàng nào chưa bán trong kho!", LOAI_GHI_CHU);
            return;
        }
    }

    switch (KieuSapXep) {
        case 1:
            sort(DanhSach.begin(), DanhSach.end(),
                 [](const ThongTinMatHang& A, const ThongTinMatHang& B) {
                     return A.GiaBan > B.GiaBan;
                 });
            break;
        case 3:
            sort(DanhSach.begin(), DanhSach.end(),
                 [](const ThongTinMatHang& A, const ThongTinMatHang& B) {
                     return A.TenMatHang < B.TenMatHang;
                 });
            break;
        case 2:
        case 4:
        default:
            sort(DanhSach.begin(), DanhSach.end(),
                 [](const ThongTinMatHang& A, const ThongTinMatHang& B) {
                     return A.GiaBan < B.GiaBan;
                 });
            break;
    }

    ClearScreen();
    int RongBang = HienGiaNhap ? 94 : 76;
    VeTieuDeForm("DANH SÁCH KHO HÀNG",
                 "Tổng số lượng: " + to_string(DanhSach.size()) + " thiết bị",
                 RongBang);

    int LeTrai = TinhLeTraiCanGiua(RongBang);
    string KhoangLe(LeTrai, ' ');

    if (HienGiaNhap) {
        string TieuDeCot = "  " + CanTraiUTF8("STT", 5)
                         + CanTraiUTF8("Tên mặt hàng", 24)
                         + CanTraiUTF8("Số Seri", 15)
                         + CanTraiUTF8("Giá nhập (Triệu VNĐ)", 18)
                         + CanTraiUTF8("Giá bán (Triệu VNĐ)", 18)
                         + CanTraiUTF8("Tình trạng", 12);
        cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

        int Stt = 0;
        for (const auto& Mh : DanhSach) {
            Stt++;
            const char* MauNen = (Stt % 2 == 1) ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
            string Dong = "  " + CanTraiUTF8(to_string(Stt), 5)
                        + CanTraiUTF8(Mh.TenMatHang, 24)
                        + CanTraiUTF8(Mh.SoSeri, 15)
                        + CanTraiUTF8(DinhDangTien(Mh.GiaNhap), 18)
                        + CanTraiUTF8(DinhDangTien(Mh.GiaBan), 18)
                        + CanTraiUTF8(Mh.DaBan ? "Đã bán" : "Chưa bán", 12);
            cout << KhoangLe << MauNen << CanTraiUTF8(Dong, RongBang) << "\033[0m\n";
        }
    } else {
        string TieuDeCot = "  " + CanTraiUTF8("STT", 5)
                         + CanTraiUTF8("Tên mặt hàng", 24)
                         + CanTraiUTF8("Số Seri", 15)
                         + CanTraiUTF8("Giá bán (Triệu VNĐ)", 18)
                         + CanTraiUTF8("Tình trạng", 12);
        cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

        int Stt = 0;
        for (const auto& Mh : DanhSach) {
            Stt++;
            const char* MauNen = (Stt % 2 == 1) ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
            string Dong = "  " + CanTraiUTF8(to_string(Stt), 5)
                        + CanTraiUTF8(Mh.TenMatHang, 24)
                        + CanTraiUTF8(Mh.SoSeri, 15)
                        + CanTraiUTF8(DinhDangTien(Mh.GiaBan), 18)
                        + CanTraiUTF8(Mh.DaBan ? "Đã bán" : "Chưa bán", 12);
            cout << KhoangLe << MauNen << CanTraiUTF8(Dong, RongBang) << "\033[0m\n";
        }
    }
}

void TuVanBanHang() {
    ClearScreen();
    vector<ThongTinMatHang> DanhSach = DocToanBoKhoHang();

    VeTieuDeForm("TƯ VẤN BÁN HÀNG",
                 "(Gợi ý thiết bị chưa bán phù hợp với ngân sách khách hàng)",
                 58);

    if (DanhSach.empty()) {
        InThongBaoForm("Kho hàng hiện đang rỗng, không thể tư vấn!", LOAI_LOI);
        return;
    }

    double NganSach = NhapSoThucKhongAm("Ngân sách (Triệu VNĐ)");

    vector<ThongTinMatHang> PhuHop;
    for (const auto& Mh : DanhSach) {
        if (!Mh.DaBan && Mh.GiaBan <= NganSach) PhuHop.push_back(Mh);
    }

    if (PhuHop.empty()) {
        cout << "\n";
        InThongBaoForm("Rất tiếc, không có sản phẩm nào phù hợp với ngân sách "
                       + DinhDangTien(NganSach) + " Triệu VNĐ!", LOAI_LOI);
        return;
    }

    sort(PhuHop.begin(), PhuHop.end(),
         [](const ThongTinMatHang& A, const ThongTinMatHang& B) {
             return A.GiaBan < B.GiaBan;
         });

    cout << "\n";
    int RongBang = 94;
    int LeTrai = TinhLeTraiCanGiua(RongBang);
    string KhoangLe(LeTrai, ' ');

    InDongCanGiua("Ngân sách: " + DinhDangTien(NganSach) + " Triệu VNĐ  |  Số máy phù hợp: "
                  + to_string(PhuHop.size()), "\033[92;1m");
    cout << "\n";

    string TieuDeCot = "  " + CanTraiUTF8("Tiêu chí", 20)
                     + CanTraiUTF8("Tên mặt hàng", 24)
                     + CanTraiUTF8("Số Seri", 14)
                     + CanTraiUTF8("Giá bán (Triệu VNĐ)", 17)
                     + CanTraiUTF8("Tiết kiệm (Triệu VNĐ)", 17);
    cout << KhoangLe << "\033[48;5;236m\033[93;1m" << CanTraiUTF8(TieuDeCot, RongBang) << "\033[0m\n";

    auto InDongGoiY = [&](const string& TieuChi, const ThongTinMatHang& Mh, bool DongLe) {
        const char* MauNen = DongLe ? "\033[48;5;235m\033[97m" : "\033[48;5;237m\033[97m";
        string Dong = "  " + CanTraiUTF8(TieuChi, 20)
                    + CanTraiUTF8(Mh.TenMatHang, 24)
                    + CanTraiUTF8(Mh.SoSeri, 14)
                    + CanTraiUTF8(DinhDangTien(Mh.GiaBan), 17)
                    + CanTraiUTF8(DinhDangTien(NganSach - Mh.GiaBan), 17);
        cout << KhoangLe << MauNen << CanTraiUTF8(Dong, RongBang) << "\033[0m\n";
    };

    InDongGoiY("1. Tối ưu chi phí", PhuHop.front(), true);

    if (PhuHop.size() >= 3) {
        InDongGoiY("2. Trung bình", PhuHop[PhuHop.size() / 2], false);
    }

    if (PhuHop.size() >= 2) {
        string TenMuc = (PhuHop.size() == 2) ? "2. Tốt nhất" : "3. Tốt nhất";
        InDongGoiY(TenMuc, PhuHop.back(), PhuHop.size() == 2 ? false : true);
    }
}
