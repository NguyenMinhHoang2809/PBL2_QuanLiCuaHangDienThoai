#include "TienIch.h"
#include <fstream>
#include <filesystem>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>
#include <cstdlib>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

using namespace std;
namespace fs = filesystem;

string LayNgayHeThong() {
    time_t Now = time(nullptr);
    tm* Ltm = localtime(&Now);

    ostringstream Oss;
    Oss << setw(2) << setfill('0') << Ltm->tm_mday << "-"
        << setw(2) << setfill('0') << (1 + Ltm->tm_mon) << "-"
        << setw(4) << setfill('0') << (1900 + Ltm->tm_year);
    return Oss.str();
}

static fs::path TimDuongDanTheoSoSeri(const string& SoSeri) {
    string ThuMucGoc = "DataMatHang";

    if (!fs::exists(ThuMucGoc) || !fs::is_directory(ThuMucGoc)) {
        return fs::path();
    }

    for (const auto& Entry : fs::recursive_directory_iterator(ThuMucGoc)) {
        if (!Entry.is_regular_file()) continue;
        if (Entry.path().stem().string() == SoSeri) return Entry.path();
    }

    return fs::path();
}

bool TimMatHangTheoSoSeri(const string& SoSeri, string& TenMatHangRa,
                          double& GiaNhapRa, double& GiaBanRa, bool& DaBanRoi) {
    fs::path DuongDan = TimDuongDanTheoSoSeri(SoSeri);
    if (DuongDan.empty()) return false;

    ifstream FileDoc(DuongDan);
    if (!FileDoc.is_open()) return false;

    string Dong, TenMatHang = "", GiaNhapStr = "", GiaBanStr = "", TinhTrang = "";
    while (getline(FileDoc, Dong)) {
        if (Dong.rfind("Ten Mat Hang:", 0) == 0) {
            TenMatHang = Dong.substr(Dong.find(":") + 1);
            size_t ViTriDau = TenMatHang.find_first_not_of(" \t");
            if (ViTriDau != string::npos) TenMatHang = TenMatHang.substr(ViTriDau);
        } else if (Dong.rfind("Gia Nhap:", 0) == 0) {
            GiaNhapStr = Dong.substr(Dong.find(":") + 1);
            size_t ViTriDau = GiaNhapStr.find_first_not_of(" \t");
            if (ViTriDau != string::npos) GiaNhapStr = GiaNhapStr.substr(ViTriDau);
        } else if (Dong.rfind("Gia Ban:", 0) == 0) {
            GiaBanStr = Dong.substr(Dong.find(":") + 1);
            size_t ViTriDau = GiaBanStr.find_first_not_of(" \t");
            if (ViTriDau != string::npos) GiaBanStr = GiaBanStr.substr(ViTriDau);
        } else if (Dong.rfind("Tinh Trang:", 0) == 0) {
            TinhTrang = Dong.substr(Dong.find(":") + 1);
            size_t ViTriDau = TinhTrang.find_first_not_of(" \t");
            if (ViTriDau != string::npos) TinhTrang = TinhTrang.substr(ViTriDau);
        }
    }
    FileDoc.close();

    if (GiaBanStr.empty()) return false;

    try {
        GiaBanRa = stod(GiaBanStr);
        GiaNhapRa = GiaNhapStr.empty() ? 0.0 : stod(GiaNhapStr);
    } catch (...) {
        return false;
    }

    TenMatHangRa = TenMatHang;
    DaBanRoi = (TinhTrang == "Da Ban");
    return true;
}

void DanhDauMatHangDaBan(const string& SoSeri, const string& MaKhachHang) {
    fs::path DuongDan = TimDuongDanTheoSoSeri(SoSeri);
    if (DuongDan.empty()) return;

    vector<string> CacDong;
    string Dong;

    ifstream FileDoc(DuongDan);
    if (FileDoc.is_open()) {
        while (getline(FileDoc, Dong)) {
            CacDong.push_back(Dong);
        }
        FileDoc.close();
    }

    bool DaCoDongTinhTrang = false;
    bool DaCoDongMaKhachHang = false;

    ofstream FileGhi(DuongDan);
    if (!FileGhi.is_open()) return;

    for (const string& D : CacDong) {
        if (D.rfind("Tinh Trang:", 0) == 0) {
            FileGhi << "Tinh Trang: Da Ban\n";
            DaCoDongTinhTrang = true;
        } else if (D.rfind("Ma Khach Hang Da Mua:", 0) == 0) {
            FileGhi << "Ma Khach Hang Da Mua: " << MaKhachHang << "\n";
            DaCoDongMaKhachHang = true;
        } else {
            FileGhi << D << "\n";
        }
    }

    if (!DaCoDongTinhTrang) FileGhi << "Tinh Trang: Da Ban\n";
    if (!DaCoDongMaKhachHang) FileGhi << "Ma Khach Hang Da Mua: " << MaKhachHang << "\n";

    FileGhi.close();
}

bool SoSeriDaTonTai(const string& SoSeri) {
    return !TimDuongDanTheoSoSeri(SoSeri).empty();
}

string LayDuongDanMatHangTheoSoSeri(const string& SoSeri) {
    fs::path DuongDan = TimDuongDanTheoSoSeri(SoSeri);
    return DuongDan.empty() ? "" : DuongDan.string();
}

string ChuanHoaTenThuMuc(const string& Ten) {
    string KetQua;
    for (char C : Ten) {
        if (C != ' ') KetQua += C;
    }
    return KetQua;
}

string DinhDangTien(double SoTien) {
    long long GiaTri = static_cast<long long>(SoTien);
    bool LaSoAm = (GiaTri < 0);
    if (LaSoAm) GiaTri = -GiaTri;

    string ChuoiSo = to_string(GiaTri);
    string KetQua;
    int Dem = 0;

    for (int I = static_cast<int>(ChuoiSo.length()) - 1; I >= 0; --I) {
        KetQua += ChuoiSo[I];
        Dem++;
        if (Dem % 3 == 0 && I != 0) KetQua += '.';
    }

    if (LaSoAm) KetQua += '-';
    reverse(KetQua.begin(), KetQua.end());
    return KetQua;
}

void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static bool G_HoTroANSI = false;

static const char* const ANSI_LUU_CON_TRO   = "\x1b" "7";
static const char* const ANSI_KHOI_PHUC     = "\x1b" "8";
static const char* const ANSI_MAU_DO        = "\033[91;1m";
static const char* const ANSI_TIEU_DE       = "\033[48;5;236m\033[91;1m";
static const char* const ANSI_NHAN_FORM     = "\033[48;5;236m\033[97;1m";
static const char* const ANSI_O_NHAP_FORM   = "\033[48;5;238m\033[97m";
static const char* const ANSI_NUT_THUONG    = "\033[48;5;242m\033[97m";
static const char* const ANSI_NUT_SANG      = "\033[48;5;248m\033[97;1m";
static const char* const ANSI_RESET_MAU     = "\033[0m";

static size_t BoQuaKhoangTrangVaCommentJson(const string& S, size_t I) {
    while (I < S.size()) {
        if (S[I] == ' ' || S[I] == '\t' || S[I] == '\r' || S[I] == '\n') {
            I++;
        } else if (S[I] == '/' && I + 1 < S.size() && S[I + 1] == '/') {
            I += 2;
            while (I < S.size() && S[I] != '\n') I++;
        } else if (S[I] == '/' && I + 1 < S.size() && S[I + 1] == '*') {
            I += 2;
            while (I + 1 < S.size() && !(S[I] == '*' && S[I + 1] == '/')) I++;
            if (I + 1 < S.size()) I += 2;
        } else {
            break;
        }
    }
    return I;
}

static size_t TimCuoiChuoiJson(const string& S, size_t ViTriMo) {
    for (size_t I = ViTriMo + 1; I < S.size(); ++I) {
        if (S[I] == '\\') {
            I++;
        } else if (S[I] == '"') {
            return I;
        }
    }
    return string::npos;
}

static size_t TimCapNgoacNhonJson(const string& S, size_t ViTriMo) {
    int Cap = 0;
    for (size_t I = ViTriMo; I < S.size(); ++I) {
        if (S[I] == '"') {
            size_t Cuoi = TimCuoiChuoiJson(S, I);
            if (Cuoi == string::npos) return string::npos;
            I = Cuoi;
        } else if (S[I] == '/' && I + 1 < S.size() && (S[I + 1] == '/' || S[I + 1] == '*')) {
            I = BoQuaKhoangTrangVaCommentJson(S, I) - 1;
        } else if (S[I] == '{') {
            Cap++;
        } else if (S[I] == '}') {
            Cap--;
            if (Cap == 0) return I;
        }
    }
    return string::npos;
}

static bool TimKhoaJsonCap1(const string& KhoiObj, const string& TenKhoa,
                            size_t& ViTriKhoaOut, size_t& ViTriHaiChamOut) {
    int CapNgoacNhon = 0;
    int CapNgoacVuong = 0;

    for (size_t I = 0; I < KhoiObj.size(); ++I) {
        char C = KhoiObj[I];
        if (C == '"') {
            size_t CuoiChuoi = TimCuoiChuoiJson(KhoiObj, I);
            if (CuoiChuoi == string::npos) return false;

            if (CapNgoacNhon == 1 && CapNgoacVuong == 0) {
                string NoiDungChuoi = KhoiObj.substr(I + 1, CuoiChuoi - I - 1);
                size_t SauChuoi = BoQuaKhoangTrangVaCommentJson(KhoiObj, CuoiChuoi + 1);
                if (SauChuoi < KhoiObj.size() && KhoiObj[SauChuoi] == ':' && NoiDungChuoi == TenKhoa) {
                    ViTriKhoaOut = I;
                    ViTriHaiChamOut = SauChuoi;
                    return true;
                }
            }
            I = CuoiChuoi;
        } else if (C == '/' && I + 1 < KhoiObj.size() && (KhoiObj[I + 1] == '/' || KhoiObj[I + 1] == '*')) {
            I = BoQuaKhoangTrangVaCommentJson(KhoiObj, I) - 1;
        } else if (C == '{') {
            CapNgoacNhon++;
        } else if (C == '}') {
            CapNgoacNhon--;
        } else if (C == '[') {
            CapNgoacVuong++;
        } else if (C == ']') {
            CapNgoacVuong--;
        }
    }
    return false;
}

static bool CapNhatThuocTinhJsonNeuCo(string& KhoiObj, const string& TenKhoa, const string& GiaTriJsonMoi) {
    size_t ViTriKhoa = 0, ViTriHaiCham = 0;
    if (!TimKhoaJsonCap1(KhoiObj, TenKhoa, ViTriKhoa, ViTriHaiCham)) {
        return false;
    }

    size_t DauGiaTri = BoQuaKhoangTrangVaCommentJson(KhoiObj, ViTriHaiCham + 1);
    if (DauGiaTri >= KhoiObj.size()) return false;

    size_t CuoiGiaTri = DauGiaTri;
    if (KhoiObj[DauGiaTri] == '"') {
        size_t DongChuoi = TimCuoiChuoiJson(KhoiObj, DauGiaTri);
        if (DongChuoi == string::npos) return false;
        CuoiGiaTri = DongChuoi + 1;
    } else if (KhoiObj[DauGiaTri] == '{') {
        size_t DongObj = TimCapNgoacNhonJson(KhoiObj, DauGiaTri);
        if (DongObj == string::npos) return false;
        CuoiGiaTri = DongObj + 1;
    } else {
        while (CuoiGiaTri < KhoiObj.size() &&
               KhoiObj[CuoiGiaTri] != ',' &&
               KhoiObj[CuoiGiaTri] != '}' &&
               KhoiObj[CuoiGiaTri] != '\r' &&
               KhoiObj[CuoiGiaTri] != '\n' &&
               KhoiObj[CuoiGiaTri] != ' ' &&
               KhoiObj[CuoiGiaTri] != '\t') {
            CuoiGiaTri++;
        }
    }

    KhoiObj.replace(DauGiaTri, CuoiGiaTri - DauGiaTri, GiaTriJsonMoi);
    return true;
}

void CaiDatHinhNenWindowsTerminal() {
#ifdef _WIN32
    try {
        fs::path DuongDanAnh;
        if (fs::exists("background.jpg")) {
            DuongDanAnh = fs::absolute("background.jpg");
        } else if (fs::exists("background.png")) {
            DuongDanAnh = fs::absolute("background.png");
        } else {
            wchar_t BufExe[MAX_PATH] = { 0 };
            if (GetModuleFileNameW(nullptr, BufExe, MAX_PATH) > 0) {
                fs::path ThuMucExe = fs::path(BufExe).parent_path();
                if (fs::exists(ThuMucExe / "background.jpg")) {
                    DuongDanAnh = fs::absolute(ThuMucExe / "background.jpg");
                } else if (fs::exists(ThuMucExe / "background.png")) {
                    DuongDanAnh = fs::absolute(ThuMucExe / "background.png");
                }
            }
        }

        if (DuongDanAnh.empty()) return;

        string DuongDanJson = DuongDanAnh.string();
        replace(DuongDanJson.begin(), DuongDanJson.end(), '\\', '/');

        string DuongDanEscaped;
        for (char C : DuongDanJson) {
            if (C == '/') DuongDanEscaped += "\\\\";
            else DuongDanEscaped += C;
        }

        const char* LocalAppData = getenv("LOCALAPPDATA");
        if (LocalAppData == nullptr || LocalAppData[0] == '\0') return;

        string ThuMucLocal(LocalAppData);
        vector<string> DsDuongDanSettings = {
            ThuMucLocal + "\\Packages\\Microsoft.WindowsTerminal_8wekyb3d8bbwe\\LocalState\\settings.json",
            ThuMucLocal + "\\Packages\\Microsoft.WindowsTerminalPreview_8wekyb3d8bbwe\\LocalState\\settings.json"
        };

        for (const string& DuongDanSettings : DsDuongDanSettings) {
            if (!fs::exists(DuongDanSettings)) continue;

            ifstream FileDoc(DuongDanSettings, ios::binary);
            if (!FileDoc.is_open()) continue;
            ostringstream Buffer;
            Buffer << FileDoc.rdbuf();
            string NoiDung = Buffer.str();
            FileDoc.close();

            size_t MoRoot = BoQuaKhoangTrangVaCommentJson(NoiDung, 0);
            if (MoRoot >= NoiDung.size() || NoiDung[MoRoot] != '{') continue;
            size_t DongRoot = TimCapNgoacNhonJson(NoiDung, MoRoot);
            if (DongRoot == string::npos) continue;

            string KhoiRoot = NoiDung.substr(MoRoot, DongRoot - MoRoot + 1);
            size_t VtKhoaProfiles = 0, VtHaiChamProfiles = 0;
            if (!TimKhoaJsonCap1(KhoiRoot, "profiles", VtKhoaProfiles, VtHaiChamProfiles)) continue;

            size_t MoProfiles = BoQuaKhoangTrangVaCommentJson(NoiDung, MoRoot + VtHaiChamProfiles + 1);
            if (MoProfiles >= NoiDung.size() || NoiDung[MoProfiles] != '{') continue;
            size_t DongProfiles = TimCapNgoacNhonJson(NoiDung, MoProfiles);
            if (DongProfiles == string::npos) continue;

            string KhoiProfiles = NoiDung.substr(MoProfiles, DongProfiles - MoProfiles + 1);
            size_t VtKhoaDefaults = 0, VtHaiChamDefaults = 0;

            if (TimKhoaJsonCap1(KhoiProfiles, "defaults", VtKhoaDefaults, VtHaiChamDefaults)) {
                size_t MoDefaults = BoQuaKhoangTrangVaCommentJson(KhoiProfiles, VtHaiChamDefaults + 1);
                if (MoDefaults >= KhoiProfiles.size() || KhoiProfiles[MoDefaults] != '{') continue;
                size_t DongDefaults = TimCapNgoacNhonJson(KhoiProfiles, MoDefaults);
                if (DongDefaults == string::npos) continue;

                string KhoiDefaults = KhoiProfiles.substr(MoDefaults, DongDefaults - MoDefaults + 1);

                size_t VtKhoaBg = 0, VtHaiChamBg = 0;
                if (TimKhoaJsonCap1(KhoiDefaults, "backgroundImage", VtKhoaBg, VtHaiChamBg)) {
                    size_t DauGiaTriBg = BoQuaKhoangTrangVaCommentJson(KhoiDefaults, VtHaiChamBg + 1);
                    if (DauGiaTriBg < KhoiDefaults.size() && KhoiDefaults[DauGiaTriBg] == '"') {
                        size_t CuoiGiaTriBg = TimCuoiChuoiJson(KhoiDefaults, DauGiaTriBg);
                        if (CuoiGiaTriBg != string::npos) {
                            string GiaTriBgHienTai = KhoiDefaults.substr(DauGiaTriBg + 1, CuoiGiaTriBg - DauGiaTriBg - 1);
                            if (GiaTriBgHienTai == DuongDanJson || GiaTriBgHienTai == DuongDanEscaped) {
                                continue;
                            }
                        }
                    }
                }

                vector<string> CanChen;
                if (!CapNhatThuocTinhJsonNeuCo(KhoiDefaults, "backgroundImage", "\"" + DuongDanJson + "\"")) {
                    CanChen.push_back("\"backgroundImage\": \"" + DuongDanJson + "\"");
                }
                if (!CapNhatThuocTinhJsonNeuCo(KhoiDefaults, "backgroundImageOpacity", "0.3")) {
                    CanChen.push_back("\"backgroundImageOpacity\": 0.3");
                }
                if (!CapNhatThuocTinhJsonNeuCo(KhoiDefaults, "backgroundImageStretchMode", "\"uniformToFill\"")) {
                    CanChen.push_back("\"backgroundImageStretchMode\": \"uniformToFill\"");
                }

                if (!CanChen.empty()) {
                    string ChuoiChen;
                    for (size_t K = 0; K < CanChen.size(); ++K) {
                        ChuoiChen += "\n            " + CanChen[K];
                        if (K + 1 < CanChen.size()) ChuoiChen += ",";
                    }

                    size_t ViTriThuocTinhDau = BoQuaKhoangTrangVaCommentJson(KhoiDefaults, 1);
                    if (ViTriThuocTinhDau < KhoiDefaults.size() && KhoiDefaults[ViTriThuocTinhDau] == '"') {
                        KhoiDefaults.insert(ViTriThuocTinhDau,
                                            ChuoiChen.substr(1) + ",\n            ");
                    } else {
                        ChuoiChen += "\n        ";
                        KhoiDefaults.insert(KhoiDefaults.size() - 1, ChuoiChen);
                    }
                }

                KhoiProfiles.replace(MoDefaults, DongDefaults - MoDefaults + 1, KhoiDefaults);
                NoiDung.replace(MoProfiles, DongProfiles - MoProfiles + 1, KhoiProfiles);
            } else {
                string KhoiDefaultsMoi =
                    "\n        \"defaults\": {\n"
                    "            \"backgroundImage\": \"" + DuongDanJson + "\",\n"
                    "            \"backgroundImageOpacity\": 0.3,\n"
                    "            \"backgroundImageStretchMode\": \"uniformToFill\"\n"
                    "        }";
                size_t ViTriDauProfiles = BoQuaKhoangTrangVaCommentJson(KhoiProfiles, 1);
                if (ViTriDauProfiles < KhoiProfiles.size() && KhoiProfiles[ViTriDauProfiles] == '"') {
                    KhoiDefaultsMoi += ",";
                }
                KhoiProfiles.insert(1, KhoiDefaultsMoi);
                NoiDung.replace(MoProfiles, DongProfiles - MoProfiles + 1, KhoiProfiles);
            }

            ofstream FileGhi(DuongDanSettings, ios::binary | ios::trunc);
            if (FileGhi.is_open()) {
                FileGhi << NoiDung;
                FileGhi.close();
            }
        }
    } catch (...) {
    }
#endif
}

void KhoiTaoConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE HOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD CheDo = 0;
    if (HOut != INVALID_HANDLE_VALUE && GetConsoleMode(HOut, &CheDo)) {
        G_HoTroANSI = SetConsoleMode(HOut, CheDo | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
    }

    CaiDatHinhNenWindowsTerminal();
#else
    G_HoTroANSI = true;
#endif
}

int DoRongHienThi(const string& S) {
    int Dem = 0;
    for (unsigned char C : S) {
        if ((C & 0xC0) != 0x80) Dem++;
    }
    return Dem;
}

static string CatTheoDoRong(const string& S, int ToiDa) {
    if (ToiDa <= 0) return "";
    int Dem = 0;
    for (size_t I = 0; I < S.size(); ++I) {
        unsigned char C = static_cast<unsigned char>(S[I]);
        if ((C & 0xC0) != 0x80) {
            if (Dem == ToiDa) return S.substr(0, I);
            Dem++;
        }
    }
    return S;
}

int LayChieuRongConsole() {
#ifdef _WIN32
    HANDLE HOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    if (HOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(HOut, &Csbi)) {
        int Rong = Csbi.srWindow.Right - Csbi.srWindow.Left + 1;
        if (Rong >= 40) return Rong;
    }
#endif
    return 100;
}

int TinhLeTraiCanGiua(int ChieuRongKhoi) {
    int RongMH = LayChieuRongConsole();
    return max(0, (RongMH - ChieuRongKhoi) / 2);
}

void InDongCanGiua(const string& NoiDung, const char* MaMauANSI) {
    int Rong = DoRongHienThi(NoiDung);
    int LeTrai = TinhLeTraiCanGiua(Rong);
    cout << string(LeTrai, ' ');
    if (MaMauANSI && MaMauANSI[0] != '\0') {
        cout << MaMauANSI << NoiDung << ANSI_RESET_MAU << "\n";
    } else {
        cout << NoiDung << "\n";
    }
}

void VeTieuDeForm(const string& TieuDe, const string& GhiChu, int RongKhung) {
    int Rong = max(RongKhung, DoRongHienThi(TieuDe) + 8);
    int LeTrai = TinhLeTraiCanGiua(Rong);
    string KhoangLe(LeTrai, ' ');

    int RongChu = DoRongHienThi(TieuDe);
    int DemTrai = max(0, (Rong - RongChu) / 2);
    int DemPhai = max(0, Rong - RongChu - DemTrai);

    cout << "\n";
    cout << KhoangLe << ANSI_TIEU_DE << string(Rong, ' ') << ANSI_RESET_MAU << "\n";
    cout << KhoangLe << ANSI_TIEU_DE << string(DemTrai, ' ') << TieuDe << string(DemPhai, ' ') << ANSI_RESET_MAU << "\n";
    cout << KhoangLe << ANSI_TIEU_DE << string(Rong, ' ') << ANSI_RESET_MAU << "\n";

    if (!GhiChu.empty()) {
        InDongCanGiua(GhiChu, "\033[90m");
    }
    cout << "\n";
}

void InDongTrongKhungForm(const string& NoiDung, int RongKhung, const char* MaMauANSI) {
    int LeTrai = TinhLeTraiCanGiua(RongKhung);
    string NoiDungCat = CatTheoDoRong(NoiDung, max(0, RongKhung - 4));
    int DemPhai = max(0, RongKhung - 2 - DoRongHienThi(NoiDungCat));
    cout << string(LeTrai, ' ') << MaMauANSI << "  " << NoiDungCat
         << string(DemPhai, ' ') << ANSI_RESET_MAU << "\n";
}

void InThongBaoForm(const string& NoiDung, LoaiThongBaoForm Loai) {
    switch (Loai) {
        case LOAI_LOI:
            InDongCanGiua("(!) " + NoiDung, "\033[91;1m");
            break;
        case LOAI_THANH_CONG:
            InDongCanGiua("[OK] " + NoiDung, "\033[92;1m");
            break;
        case LOAI_GHI_CHU:
            InDongCanGiua(NoiDung, "\033[90m");
            break;
        case LOAI_THONG_TIN:
        default:
            InDongCanGiua(NoiDung, "\033[97m");
            break;
    }
}

static string ChuanHoaNhanForm(const string& Nhan) {
    size_t Dau = Nhan.find_first_not_of(" \t");
    if (Dau == string::npos) return "";
    size_t Cuoi = Nhan.find_last_not_of(" \t:");
    if (Cuoi == string::npos || Cuoi < Dau) return Nhan.substr(Dau);
    return Nhan.substr(Dau, Cuoi - Dau + 1);
}

void InTruongDaNhapForm(const string& Nhan, const string& GiaTri, int RongKhung, int RongNhan) {
    string NhanSach = ChuanHoaNhanForm(Nhan);
    RongNhan = max(RongNhan, DoRongHienThi(NhanSach));
    string NhanCat = CatTheoDoRong(NhanSach, RongNhan);
    int DemNhan = max(0, RongNhan - DoRongHienThi(NhanCat));
    int RongCotNhan = RongNhan + 4;
    int RongO = max(10, RongKhung - RongCotNhan);

    string GiaTriCat = CatTheoDoRong(GiaTri, max(0, RongO - 2));
    int DemGiaTri = max(0, RongO - 1 - DoRongHienThi(GiaTriCat));
    int LeTrai = TinhLeTraiCanGiua(RongCotNhan + RongO);

    cout << string(LeTrai, ' ')
         << ANSI_NHAN_FORM << "  " << NhanCat << string(DemNhan, ' ') << ": "
         << ANSI_O_NHAP_FORM << " " << GiaTriCat << string(DemGiaTri, ' ')
         << ANSI_RESET_MAU << "\n";
}

#ifdef _WIN32
static bool NhapChuoiFormWin32(const string& NhanCat, int DemNhan, int RongCotNhan, int RongO,
                               int TongRong, const string& ThongBaoLoi, bool ChoPhepRong,
                               string& KetQuaRa);
static bool ChoNutQuayLaiWin32();
#endif

void XoaDongTruocForm(int SoDong) {
    if (SoDong <= 0) return;
    for (int I = 0; I < SoDong; ++I) {
        cout << "\033[A\r\033[2K";
    }
    cout << flush;
}

string NhapChuoiForm(const string& Nhan,
                     const string& ThongBaoLoi,
                     bool ChoPhepRong,
                     int RongKhung,
                     int RongNhan) {
    string NhanSach = ChuanHoaNhanForm(Nhan);
    RongNhan = max(RongNhan, DoRongHienThi(NhanSach));
    string NhanCat = CatTheoDoRong(NhanSach, RongNhan);
    int DemNhan = max(0, RongNhan - DoRongHienThi(NhanCat));
    int RongCotNhan = RongNhan + 4;
    int RongO = max(10, RongKhung - RongCotNhan);
    int TongRong = RongCotNhan + RongO;

#ifdef _WIN32
    {
        string KetQuaWin32;
        if (NhapChuoiFormWin32(NhanCat, DemNhan, RongCotNhan, RongO, TongRong,
                               ThongBaoLoi, ChoPhepRong, KetQuaWin32)) {
            return KetQuaWin32;
        }
    }
#endif

    string LoiHienTai = ThongBaoLoi;

    while (true) {
        int LeTrai = TinhLeTraiCanGiua(TongRong);

        if (G_HoTroANSI) {
            cout << string(LeTrai, ' ')
                 << ANSI_NHAN_FORM << "  " << NhanCat << string(DemNhan, ' ') << ": "
                 << ANSI_O_NHAP_FORM << " " << ANSI_LUU_CON_TRO
                 << string(max(0, RongO - 1), ' ') << ANSI_RESET_MAU;

            if (!LoiHienTai.empty()) {
                string ChuoiLoi = "(!) " + LoiHienTai;
                int LeLoi = TinhLeTraiCanGiua(DoRongHienThi(ChuoiLoi));
                cout << "\n\r\033[2K" << string(LeLoi, ' ')
                     << ANSI_MAU_DO << ChuoiLoi << ANSI_RESET_MAU;
            } else {
                cout << "\n\r\033[2K";
            }

            cout << ANSI_KHOI_PHUC << ANSI_O_NHAP_FORM << flush;
        } else {
            if (!LoiHienTai.empty()) {
                InThongBaoForm(LoiHienTai, LOAI_LOI);
            }
            cout << string(LeTrai, ' ') << "  " << NhanCat << string(DemNhan, ' ') << ": " << flush;
        }

        string Dong;
        if (!getline(cin, Dong)) {
            cin.clear();
            cout << ANSI_RESET_MAU << "\n";
            return "";
        }

        if (G_HoTroANSI) {
            cout << ANSI_RESET_MAU << "\r\033[2K" << flush;
        }

        size_t Dau = Dong.find_first_not_of(" \t\r");
        string KetQua = "";
        if (Dau != string::npos) {
            size_t Cuoi = Dong.find_last_not_of(" \t\r");
            KetQua = Dong.substr(Dau, Cuoi - Dau + 1);
        }

        if (KetQua.empty() && !ChoPhepRong) {
            if (G_HoTroANSI) XoaDongTruocForm(1);
            LoiHienTai = "Vui lòng không để trống trường này!";
            continue;
        }

        return KetQua;
    }
}

string NhapDongKemThongBaoLoi(const string& NhanDe, const string& ThongBaoLoi) {
    return NhapChuoiForm(NhanDe, ThongBaoLoi, true);
}

void PauseScreen() {
#ifdef _WIN32
    if (ChoNutQuayLaiWin32()) return;
#endif
    cout << "\n";
    string ThongBao = "Nhấn Enter để tiếp tục...";
    int LeTrai = TinhLeTraiCanGiua(DoRongHienThi(ThongBao));
    cout << string(LeTrai, ' ') << "\033[90m" << ThongBao << ANSI_RESET_MAU << flush;

    if (cin.rdbuf()->in_avail() > 0) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.get();
}

int NhapSoNguyen(const string& ThongBao) {
    string Loi = "";
    while (true) {
        string Chuoi = NhapChuoiForm(ThongBao, Loi, false);
        try {
            size_t ViTri = 0;
            int GiaTri = stoi(Chuoi, &ViTri);
            if (ViTri == Chuoi.size()) {
                return GiaTri;
            }
        } catch (...) {}

        if (G_HoTroANSI) XoaDongTruocForm(1);
        Loi = "Dữ liệu không hợp lệ! Vui lòng nhập lại số nguyên.";
    }
}

double NhapSoThucKhongAm(const string& ThongBao) {
    string Loi = "";
    while (true) {
        string Chuoi = NhapChuoiForm(ThongBao, Loi, false);
        try {
            size_t ViTri = 0;
            double GiaTri = stod(Chuoi, &ViTri);
            if (ViTri == Chuoi.size()) {
                if (GiaTri < 0) {
                    if (G_HoTroANSI) XoaDongTruocForm(1);
                    Loi = "Giá trị không được âm! Vui lòng nhập lại.";
                    continue;
                }
                return GiaTri;
            }
        } catch (...) {}

        if (G_HoTroANSI) XoaDongTruocForm(1);
        Loi = "Dữ liệu không hợp lệ! Vui lòng nhập lại số.";
    }
}

static int ChonMenuDangSo(const string& TieuDe, const vector<string>& CacMuc) {
    ClearScreen();
    VeTieuDeForm(TieuDe);
    for (size_t I = 0; I < CacMuc.size(); ++I) {
        InDongTrongKhungForm(to_string(I + 1) + ". " + CacMuc[I]);
    }
    cout << "\n";
    while (true) {
        int Chon = NhapSoNguyen("Lựa chọn");
        if (Chon >= 1 && Chon <= static_cast<int>(CacMuc.size())) return Chon - 1;
        InThongBaoForm("Lựa chọn không hợp lệ!", LOAI_LOI);
    }
}

#ifdef _WIN32

static const int CAO_NUT = 3;

struct NutConsole {
    int X, Y, Rong;
};

static void InTaiViTri(HANDLE HOut, int X, int Y, const string& Utf8) {
    COORD ViTri = { static_cast<SHORT>(X), static_cast<SHORT>(Y) };
    SetConsoleCursorPosition(HOut, ViTri);

    int DoDai = MultiByteToWideChar(CP_UTF8, 0, Utf8.c_str(), static_cast<int>(Utf8.size()), nullptr, 0);
    if (DoDai <= 0) return;
    wstring ChuoiRong(DoDai, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, Utf8.c_str(), static_cast<int>(Utf8.size()), &ChuoiRong[0], DoDai);

    DWORD DaGhi = 0;
    WriteConsoleW(HOut, ChuoiRong.c_str(), static_cast<DWORD>(ChuoiRong.size()), &DaGhi, nullptr);
}

static void XoaManHinhWin32(HANDLE HOut, WORD Mau) {
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    if (!GetConsoleScreenBufferInfo(HOut, &Csbi)) return;

    DWORD SoO = static_cast<DWORD>(Csbi.dwSize.X) * static_cast<DWORD>(Csbi.dwSize.Y);
    COORD Goc = { 0, 0 };
    DWORD DaGhi = 0;
    FillConsoleOutputCharacterW(HOut, L' ', SoO, Goc, &DaGhi);
    FillConsoleOutputAttribute(HOut, Mau, SoO, Goc, &DaGhi);
    SetConsoleCursorPosition(HOut, Goc);
}

static void VeKhoiPhang(HANDLE HOut, int X, int Y, int Rong, const string& Nhan, const char* MaMau) {
    if (Rong <= 0) return;

    string NhanCat = CatTheoDoRong(Nhan, max(0, Rong - 2));
    int RongChu = DoRongHienThi(NhanCat);
    int LeTrai = max(0, (Rong - RongChu) / 2);
    int LePhai = max(0, Rong - RongChu - LeTrai);

    string DongTrong = string(MaMau) + string(Rong, ' ') + ANSI_RESET_MAU;
    string DongChu   = string(MaMau) + string(LeTrai, ' ') + NhanCat + string(LePhai, ' ') + ANSI_RESET_MAU;

    InTaiViTri(HOut, X, Y,     DongTrong);
    InTaiViTri(HOut, X, Y + 1, DongChu);
    InTaiViTri(HOut, X, Y + 2, DongTrong);
}

static void VeNutConsole(HANDLE HOut, const NutConsole& Nut, const string& Nhan, bool Sang) {
    VeKhoiPhang(HOut, Nut.X, Nut.Y, Nut.Rong, Nhan, Sang ? ANSI_NUT_SANG : ANSI_NUT_THUONG);
}

static const char* const NHAN_NUT_QUAY_LAI = "Quay lại";
static const int RONG_NUT_QUAY_LAI = 28;

static string WstringSangUtf8(const wstring& W) {
    if (W.empty()) return "";
    int N = WideCharToMultiByte(CP_UTF8, 0, W.c_str(), static_cast<int>(W.size()), nullptr, 0, nullptr, nullptr);
    if (N <= 0) return "";
    string S(N, '\0');
    WideCharToMultiByte(CP_UTF8, 0, W.c_str(), static_cast<int>(W.size()), &S[0], N, nullptr, nullptr);
    return S;
}

static string CatKhoangTrangHaiDau(const string& S) {
    size_t Dau = S.find_first_not_of(" \t\r\n");
    if (Dau == string::npos) return "";
    size_t Cuoi = S.find_last_not_of(" \t\r\n");
    return S.substr(Dau, Cuoi - Dau + 1);
}

static void XoaDongWin32(HANDLE HOut, int Y, WORD Mau) {
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    if (!GetConsoleScreenBufferInfo(HOut, &Csbi)) return;
    if (Y < 0 || Y >= Csbi.dwSize.Y) return;
    COORD Goc = { 0, static_cast<SHORT>(Y) };
    DWORD DaGhi = 0;
    FillConsoleOutputCharacterW(HOut, L' ', Csbi.dwSize.X, Goc, &DaGhi);
    FillConsoleOutputAttribute(HOut, Mau, Csbi.dwSize.X, Goc, &DaGhi);
}

static int DatChoTrongBenDuoi(HANDLE HOut, int SoDong) {
    cout << "\r" << string(SoDong, '\n') << flush;
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    GetConsoleScreenBufferInfo(HOut, &Csbi);
    int Y = max(0, static_cast<int>(Csbi.dwCursorPosition.Y) - SoDong);
    COORD ViTri = { 0, static_cast<SHORT>(Y) };
    SetConsoleCursorPosition(HOut, ViTri);
    return Y;
}

static NutConsole TaoNutQuayLai(HANDLE HOut, int Y) {
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    GetConsoleScreenBufferInfo(HOut, &Csbi);
    NutConsole Nut;
    Nut.Rong = RONG_NUT_QUAY_LAI;
    Nut.X = Csbi.srWindow.Left + TinhLeTraiCanGiua(Nut.Rong);
    Nut.Y = Y;
    return Nut;
}

static bool ChuotTrungNut(const NutConsole& Nut, COORD P) {
    return P.X >= Nut.X && P.X < Nut.X + Nut.Rong && P.Y >= Nut.Y && P.Y < Nut.Y + CAO_NUT;
}

static bool NhapChuoiFormWin32(const string& NhanCat, int DemNhan, int RongCotNhan, int RongO,
                               int TongRong, const string& ThongBaoLoi, bool ChoPhepRong,
                               string& KetQuaRa) {
    if (!G_HoTroANSI) return false;

    HANDLE HIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE HOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD CheDoInGoc = 0;
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    CONSOLE_CURSOR_INFO ConTroGoc;
    if (!GetConsoleMode(HIn, &CheDoInGoc) || !GetConsoleScreenBufferInfo(HOut, &Csbi)
        || !GetConsoleCursorInfo(HOut, &ConTroGoc)) {
        return false;
    }
    const WORD MauGoc = Csbi.wAttributes;
    const int Trai = Csbi.srWindow.Left;

    const int Y = DatChoTrongBenDuoi(HOut, 6);
    const int LeTrai = Trai + TinhLeTraiCanGiua(TongRong);
    const int XO = LeTrai + RongCotNhan;
    const int ToiDaHienThi = max(1, RongO - 2);

    InTaiViTri(HOut, LeTrai, Y,
               string(ANSI_NHAN_FORM) + "  " + NhanCat + string(DemNhan, ' ') + ": " + ANSI_RESET_MAU);

    NutConsole Nut = TaoNutQuayLai(HOut, Y + 3);
    bool NutSang = false;
    VeNutConsole(HOut, Nut, NHAN_NUT_QUAY_LAI, false);

    wstring GiaTri;
    string Loi = ThongBaoLoi;

    auto DatConTro = [&]() {
        int DoDai = min(static_cast<int>(GiaTri.size()), ToiDaHienThi);
        COORD ViTri = { static_cast<SHORT>(XO + 1 + DoDai), static_cast<SHORT>(Y) };
        SetConsoleCursorPosition(HOut, ViTri);
    };

    auto VeO = [&]() {
        wstring HienThi = GiaTri;
        if (HienThi.size() > static_cast<size_t>(ToiDaHienThi)) {
            HienThi = HienThi.substr(HienThi.size() - ToiDaHienThi);
        }
        int Dem = max(0, RongO - 1 - static_cast<int>(HienThi.size()));
        InTaiViTri(HOut, XO, Y,
                   string(ANSI_O_NHAP_FORM) + " " + WstringSangUtf8(HienThi) + string(Dem, ' ') + ANSI_RESET_MAU);
        DatConTro();
    };

    auto VeLoi = [&]() {
        XoaDongWin32(HOut, Y + 1, MauGoc);
        if (!Loi.empty()) {
            string ChuoiLoi = "(!) " + Loi;
            InTaiViTri(HOut, Trai + TinhLeTraiCanGiua(DoRongHienThi(ChuoiLoi)), Y + 1,
                       string(ANSI_MAU_DO) + ChuoiLoi + ANSI_RESET_MAU);
        }
        DatConTro();
    };

    auto KetThuc = [&](bool Huy) {
        SetConsoleMode(HIn, CheDoInGoc);
        SetConsoleCursorInfo(HOut, &ConTroGoc);
        for (int R = Y + 1; R <= Y + 5; ++R) XoaDongWin32(HOut, R, MauGoc);
        COORD ViTri = { 0, static_cast<SHORT>(Y + 1) };
        SetConsoleCursorPosition(HOut, ViTri);
        if (Huy) FlushConsoleInputBuffer(HIn);
    };

    SetConsoleMode(HIn, ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT);
    CONSOLE_CURSOR_INFO HienConTro = ConTroGoc;
    HienConTro.bVisible = TRUE;
    SetConsoleCursorInfo(HOut, &HienConTro);

    VeLoi();
    VeO();

    while (true) {
        INPUT_RECORD SuKien;
        DWORD SoDoc = 0;
        if (!ReadConsoleInputW(HIn, &SuKien, 1, &SoDoc) || SoDoc == 0) {
            KetThuc(false);
            KetQuaRa = CatKhoangTrangHaiDau(WstringSangUtf8(GiaTri));
            return true;
        }

        if (SuKien.EventType == KEY_EVENT) {
            const KEY_EVENT_RECORD& Phim = SuKien.Event.KeyEvent;
            if (!Phim.bKeyDown) continue;

            const WORD Vk = Phim.wVirtualKeyCode;
            const wchar_t KyTu = Phim.uChar.UnicodeChar;
            const int SoLan = (Phim.wRepeatCount > 0) ? Phim.wRepeatCount : 1;

            if (Vk == VK_ESCAPE) {
                KetThuc(true);
                throw HuyThaoTac();
            }

            if (Vk == VK_RETURN) {
                string KetQua = CatKhoangTrangHaiDau(WstringSangUtf8(GiaTri));
                if (KetQua.empty() && !ChoPhepRong) {
                    Loi = "Vui lòng không để trống trường này!";
                    VeLoi();
                    continue;
                }
                KetThuc(false);
                KetQuaRa = KetQua;
                return true;
            }

            if (Vk == VK_BACK) {
                for (int I = 0; I < SoLan && !GiaTri.empty(); ++I) {
                    GiaTri.pop_back();
                    if (!GiaTri.empty() && GiaTri.back() >= 0xD800 && GiaTri.back() <= 0xDBFF) {
                        GiaTri.pop_back();
                    }
                }
                VeO();
                continue;
            }

            if (KyTu >= 32 && KyTu != 127) {
                for (int I = 0; I < SoLan; ++I) GiaTri += KyTu;
                VeO();
            }
        } else if (SuKien.EventType == MOUSE_EVENT) {
            const MOUSE_EVENT_RECORD& Chuot = SuKien.Event.MouseEvent;
            bool Trung = ChuotTrungNut(Nut, Chuot.dwMousePosition);

            if ((Chuot.dwEventFlags == MOUSE_MOVED || Chuot.dwEventFlags == 0) && Trung != NutSang) {
                NutSang = Trung;
                VeNutConsole(HOut, Nut, NHAN_NUT_QUAY_LAI, NutSang);
                DatConTro();
            }

            if (Chuot.dwEventFlags == 0 && (Chuot.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) && Trung) {
                KetThuc(true);
                throw HuyThaoTac();
            }
        }
    }
}

static bool ChoNutQuayLaiWin32() {
    if (!G_HoTroANSI) return false;

    HANDLE HIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE HOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD CheDoInGoc = 0;
    CONSOLE_SCREEN_BUFFER_INFO Csbi;
    CONSOLE_CURSOR_INFO ConTroGoc;
    if (!GetConsoleMode(HIn, &CheDoInGoc) || !GetConsoleScreenBufferInfo(HOut, &Csbi)
        || !GetConsoleCursorInfo(HOut, &ConTroGoc)) {
        return false;
    }

    cout << "\n" << flush;
    const int Y = DatChoTrongBenDuoi(HOut, 4);
    NutConsole Nut = TaoNutQuayLai(HOut, Y);

    SetConsoleMode(HIn, ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT);
    CONSOLE_CURSOR_INFO AnConTro = ConTroGoc;
    AnConTro.bVisible = FALSE;
    SetConsoleCursorInfo(HOut, &AnConTro);

    bool NutSang = false;
    VeNutConsole(HOut, Nut, NHAN_NUT_QUAY_LAI, false);

    while (true) {
        INPUT_RECORD SuKien;
        DWORD SoDoc = 0;
        if (!ReadConsoleInputW(HIn, &SuKien, 1, &SoDoc) || SoDoc == 0) break;

        if (SuKien.EventType == KEY_EVENT && SuKien.Event.KeyEvent.bKeyDown) {
            WORD Vk = SuKien.Event.KeyEvent.wVirtualKeyCode;
            if (Vk == VK_ESCAPE || Vk == VK_RETURN) break;
        } else if (SuKien.EventType == MOUSE_EVENT) {
            const MOUSE_EVENT_RECORD& Chuot = SuKien.Event.MouseEvent;
            bool Trung = ChuotTrungNut(Nut, Chuot.dwMousePosition);
            if ((Chuot.dwEventFlags == MOUSE_MOVED || Chuot.dwEventFlags == 0) && Trung != NutSang) {
                NutSang = Trung;
                VeNutConsole(HOut, Nut, NHAN_NUT_QUAY_LAI, NutSang);
            }
            if (Chuot.dwEventFlags == 0 && (Chuot.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) && Trung) {
                break;
            }
        }
    }

    SetConsoleMode(HIn, CheDoInGoc);
    SetConsoleCursorInfo(HOut, &ConTroGoc);
    FlushConsoleInputBuffer(HIn);
    COORD ViTri = { 0, static_cast<SHORT>(Y + CAO_NUT) };
    SetConsoleCursorPosition(HOut, ViTri);
    return true;
}

int ChonMenuConsole(const string& TieuDe, const vector<string>& CacMuc) {
    const int SoMuc = static_cast<int>(CacMuc.size());
    if (SoMuc == 0) return -1;

    HANDLE HIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE HOut = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD CheDoInGoc = 0;
    DWORD CheDoOutGoc = 0;
    CONSOLE_SCREEN_BUFFER_INFO CsbiGoc;
    CONSOLE_CURSOR_INFO ConTroGoc;
    if (!GetConsoleMode(HIn, &CheDoInGoc) || !GetConsoleMode(HOut, &CheDoOutGoc)
        || !GetConsoleScreenBufferInfo(HOut, &CsbiGoc) || !GetConsoleCursorInfo(HOut, &ConTroGoc)) {
        return ChonMenuDangSo(TieuDe, CacMuc);
    }
    const WORD MauGoc = CsbiGoc.wAttributes;

    cout << flush;

    SetConsoleMode(HOut, CheDoOutGoc | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleMode(HIn, ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT);

    CONSOLE_CURSOR_INFO AnConTro = ConTroGoc;
    AnConTro.bVisible = FALSE;
    SetConsoleCursorInfo(HOut, &AnConTro);

    vector<NutConsole> CacNut(SoMuc);
    int DangChon = 0;
    int SoHang = SoMuc;
    int SoCot = 1;

    auto VeToanBo = [&]() {
        XoaManHinhWin32(HOut, MauGoc);

        CONSOLE_SCREEN_BUFFER_INFO Csbi;
        GetConsoleScreenBufferInfo(HOut, &Csbi);
        const int Trai = Csbi.srWindow.Left;
        const int Tren = Csbi.srWindow.Top;
        const int RongMH = Csbi.srWindow.Right - Csbi.srWindow.Left + 1;
        const int CaoMH = Csbi.srWindow.Bottom - Csbi.srWindow.Top + 1;

        int RongNut = 28;
        for (const string& Muc : CacMuc) RongNut = max(RongNut, DoRongHienThi(Muc) + 4);
        RongNut = min(RongNut, max(10, RongMH - 4));

        int RongTieuDe = max(DoRongHienThi(TieuDe) + 8, 28);
        RongTieuDe = min(RongTieuDe, max(10, RongMH - 4));
        int XTieuDe = Trai + max(0, (RongMH - RongTieuDe) / 2);
        VeKhoiPhang(HOut, XTieuDe, Tren + 1, RongTieuDe, TieuDe, ANSI_TIEU_DE);

        const int YBatDau = Tren + 5;
        const int CaoKhaDung = CaoMH - 5 - 1;
        const int CauHinh[4][2] = { {1, 1}, {1, 0}, {2, 1}, {2, 0} };
        int KhoangCach = 0;
        for (int K = 0; K < 4; ++K) {
            SoCot = CauHinh[K][0];
            KhoangCach = CauHinh[K][1];
            SoHang = (SoMuc + SoCot - 1) / SoCot;
            int CaoCan = SoHang * CAO_NUT + (SoHang - 1) * KhoangCach;
            if (CaoCan <= CaoKhaDung) break;
        }
        if (SoCot == 2) RongNut = min(RongNut, (RongMH - 6) / 2);

        int CaoCan = SoHang * CAO_NUT + (SoHang - 1) * KhoangCach;
        int TongRong = SoCot * RongNut + (SoCot - 1) * 4;
        int X0 = Trai + max(0, (RongMH - TongRong) / 2);
        int Y0 = YBatDau + max(0, (CaoKhaDung - CaoCan) / 2);

        for (int I = 0; I < SoMuc; ++I) {
            int Cot = I / SoHang;
            int Hang = I % SoHang;
            CacNut[I].X = X0 + Cot * (RongNut + 4);
            CacNut[I].Y = Y0 + Hang * (CAO_NUT + KhoangCach);
            CacNut[I].Rong = RongNut;
            VeNutConsole(HOut, CacNut[I], CacMuc[I], I == DangChon);
        }
    };

    auto DoiChon = [&](int Moi) {
        if (Moi == DangChon || Moi < 0 || Moi >= SoMuc) return;
        VeNutConsole(HOut, CacNut[DangChon], CacMuc[DangChon], false);
        DangChon = Moi;
        VeNutConsole(HOut, CacNut[DangChon], CacMuc[DangChon], true);
    };

    auto TimNutTaiViTri = [&](COORD P) -> int {
        for (int I = 0; I < SoMuc; ++I) {
            if (P.X >= CacNut[I].X && P.X < CacNut[I].X + CacNut[I].Rong
                && P.Y >= CacNut[I].Y && P.Y < CacNut[I].Y + CAO_NUT) {
                return I;
            }
        }
        return -1;
    };

    VeToanBo();

    int KetQua = -1;
    while (KetQua < 0) {
        INPUT_RECORD SuKien;
        DWORD SoDoc = 0;
        if (!ReadConsoleInputW(HIn, &SuKien, 1, &SoDoc) || SoDoc == 0) {
            KetQua = SoMuc - 1;
            break;
        }

        if (SuKien.EventType == MOUSE_EVENT) {
            const MOUSE_EVENT_RECORD& Chuot = SuKien.Event.MouseEvent;
            int ViTri = TimNutTaiViTri(Chuot.dwMousePosition);

            if ((Chuot.dwEventFlags == MOUSE_MOVED || Chuot.dwEventFlags == 0) && ViTri >= 0) {
                DoiChon(ViTri);
            }
            if (Chuot.dwEventFlags == 0 && (Chuot.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) && ViTri >= 0) {
                KetQua = ViTri;
            }
        } else if (SuKien.EventType == KEY_EVENT && SuKien.Event.KeyEvent.bKeyDown) {
            switch (SuKien.Event.KeyEvent.wVirtualKeyCode) {
                case VK_UP:     DoiChon((DangChon - 1 + SoMuc) % SoMuc); break;
                case VK_DOWN:   DoiChon((DangChon + 1) % SoMuc); break;
                case VK_LEFT:   if (SoCot == 2) DoiChon(DangChon - SoHang); break;
                case VK_RIGHT:  if (SoCot == 2) DoiChon(DangChon + SoHang); break;
                case VK_RETURN: KetQua = DangChon; break;
                case VK_ESCAPE: KetQua = SoMuc - 1; break;
                default: break;
            }
        } else if (SuKien.EventType == WINDOW_BUFFER_SIZE_EVENT) {
            VeToanBo();
        }
    }

    XoaManHinhWin32(HOut, MauGoc);
    SetConsoleTextAttribute(HOut, MauGoc);
    SetConsoleMode(HIn, CheDoInGoc);
    SetConsoleCursorInfo(HOut, &ConTroGoc);
    FlushConsoleInputBuffer(HIn);

    return KetQua;
}

#else

int ChonMenuConsole(const string& TieuDe, const vector<string>& CacMuc) {
    return ChonMenuDangSo(TieuDe, CacMuc);
}

#endif // _WIN32

#ifndef DUNG_SDL
int ChonMenu(const string& TieuDe, const vector<string>& CacMuc) {
    return ChonMenuConsole(TieuDe, CacMuc);
}
#endif
