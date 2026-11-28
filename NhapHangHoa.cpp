#include "NhapHangHoa.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <vector>
#include <set>
#include <algorithm>
#include <system_error>

using namespace std;
namespace fs = filesystem;

enum TrangThaiSoSeri { SERI_MOI, SERI_NHAP_LAI, SERI_CON_TRONG_KHO };

static string CatKhoangTrang(const string& S) {
    size_t Dau = S.find_first_not_of(" \t\r\n");
    if (Dau == string::npos) return "";
    size_t Cuoi = S.find_last_not_of(" \t\r\n");
    return S.substr(Dau, Cuoi - Dau + 1);
}

static TrangThaiSoSeri KiemTraSoSeri(const string& SoSeri, vector<string>& LichSuBanRa,
                                     string& DuongDanCuRa) {
    LichSuBanRa.clear();
    DuongDanCuRa = LayDuongDanMatHangTheoSoSeri(SoSeri);
    if (DuongDanCuRa.empty()) return SERI_MOI;

    ifstream FileDoc(DuongDanCuRa);
    if (!FileDoc.is_open()) return SERI_CON_TRONG_KHO;

    string Dong, TinhTrang, MaKhachHang, GiaBanCu;
    while (getline(FileDoc, Dong)) {
        size_t ViTriHaiCham = Dong.find(':');
        string GiaTri = (ViTriHaiCham == string::npos) ? "" : CatKhoangTrang(Dong.substr(ViTriHaiCham + 1));

        if (Dong.rfind("Tinh Trang:", 0) == 0)                 TinhTrang = GiaTri;
        else if (Dong.rfind("Ma Khach Hang Da Mua:", 0) == 0)  MaKhachHang = GiaTri;
        else if (Dong.rfind("Gia Ban:", 0) == 0)               GiaBanCu = GiaTri;
        else if (Dong.rfind("Lich Su Ban:", 0) == 0) {
            if (!GiaTri.empty()) LichSuBanRa.push_back(GiaTri);
        }
    }
    FileDoc.close();

    if (TinhTrang != "Da Ban") {
        LichSuBanRa.clear();
        return SERI_CON_TRONG_KHO;
    }

    if (!MaKhachHang.empty()) {
        LichSuBanRa.push_back(MaKhachHang + "; " + (GiaBanCu.empty() ? "0" : GiaBanCu));
    }
    return SERI_NHAP_LAI;
}

static bool LuuMotMatHang(const string& TenMatHang, const string& SoSeri,
                           double GiaNhap, double GiaBan,
                           const vector<string>& LichSuBan = {},
                           const string& DuongDanCu = "") {
    string ThuMucCon = "DataMatHang/" + ChuanHoaTenThuMuc(TenMatHang);
    string TenFile = ThuMucCon + "/" + SoSeri + ".txt";

    fs::create_directories(ThuMucCon);
    ofstream File(TenFile, ios::trunc);
    if (!File.is_open()) return false;

    File << "Ten Mat Hang: " << TenMatHang << "\n";
    File << "So Seri: " << SoSeri << "\n";
    File << fixed << setprecision(0);
    File << "Gia Nhap: " << GiaNhap << "\n";
    File << "Gia Ban: " << GiaBan << "\n";
    File << "Tinh Trang: Chua Ban\n";
    File << "Ma Khach Hang Da Mua: \n";
    for (const string& Ls : LichSuBan) {
        File << "Lich Su Ban: " << Ls << "\n";
    }
    File.close();

    if (!DuongDanCu.empty()) {
        error_code Ec;
        if (fs::exists(DuongDanCu, Ec) && !fs::equivalent(DuongDanCu, TenFile, Ec)) {
            fs::path ThuMucCu = fs::path(DuongDanCu).parent_path();
            fs::remove(DuongDanCu, Ec);
            if (fs::exists(ThuMucCu, Ec) && fs::is_empty(ThuMucCu, Ec)) {
                fs::remove(ThuMucCu, Ec);
            }
        }
    }
    return true;
}

void TaoMatHang() {
    ClearScreen();
    VeTieuDeForm("NHẬP HÀNG HÓA MỚI",
                 "(Điền đầy đủ thông tin thiết bị để lưu vào kho)",
                 58);

    string TenMatHang = NhapChuoiForm("Nhập tên mặt hàng", "", false, 58, 20);
    string SoSeri     = NhapChuoiForm("Số seri", "", false, 58, 20);

    vector<string> LichSuBan;
    string DuongDanCu;
    TrangThaiSoSeri TrangThai = KiemTraSoSeri(SoSeri, LichSuBan, DuongDanCu);

    if (TrangThai == SERI_CON_TRONG_KHO) {
        cout << "\n";
        InThongBaoForm("Số seri này đã tồn tại và đang còn trong kho (chưa bán)!", LOAI_LOI);
        return;
    }
    if (TrangThai == SERI_NHAP_LAI) {
        InThongBaoForm("Máy này đã bán trước đây -> sẽ NHẬP LẠI vào kho (giữ nguyên hóa đơn cũ)", LOAI_GHI_CHU);
    }

    double GiaNhap = NhapSoThucKhongAm("Giá nhập (Triệu VNĐ)");
    double GiaBan  = NhapSoThucKhongAm("Giá bán (Triệu VNĐ)");

    if (!LuuMotMatHang(TenMatHang, SoSeri, GiaNhap, GiaBan, LichSuBan, DuongDanCu)) {
        cout << "\n";
        InThongBaoForm("Không thể ghi file mặt hàng!", LOAI_LOI);
        return;
    }

    cout << "\n";
    if (TrangThai == SERI_NHAP_LAI) {
        InThongBaoForm("Đã nhập lại mặt hàng thành công! (Lịch sử hóa đơn cũ được giữ nguyên)", LOAI_THANH_CONG);
    } else {
        InThongBaoForm("Đã lưu mặt hàng thành công!", LOAI_THANH_CONG);
    }
}

static bool TachDong(const string& Dong, string& TenRa, string& SeriRa,
                      double& GiaNhapRa, double& GiaBanRa) {
    string PhanConLai = Dong;

    while (!PhanConLai.empty() &&
           (PhanConLai.back() == '\r' || PhanConLai.back() == '\n')) {
        PhanConLai.pop_back();
    }
    if (PhanConLai.empty()) return false;

    vector<string> PhanTu;

    if (PhanConLai.find(',') != string::npos) {
        stringstream Ss(PhanConLai);
        string O;
        while (getline(Ss, O, ',')) {
            size_t Dau = O.find_first_not_of(" \t");
            size_t Cuoi = O.find_last_not_of(" \t");
            PhanTu.push_back(Dau == string::npos ? "" : O.substr(Dau, Cuoi - Dau + 1));
        }
        if (PhanTu.size() < 4) return false;

        TenRa = PhanTu[0];
        SeriRa = PhanTu[1];
        try {
            GiaNhapRa = stod(PhanTu[2]);
            GiaBanRa = stod(PhanTu[3]);
        } catch (...) { return false; }
    } else {
        stringstream Ss(PhanConLai);
        string O;
        while (Ss >> O) PhanTu.push_back(O);
        if (PhanTu.size() < 4) return false;

        size_t N = PhanTu.size();
        SeriRa = PhanTu[N - 3];
        try {
            GiaNhapRa = stod(PhanTu[N - 2]);
            GiaBanRa = stod(PhanTu[N - 1]);
        } catch (...) { return false; }

        TenRa = "";
        for (size_t I = 0; I + 3 < N; ++I) {
            if (!TenRa.empty()) TenRa += " ";
            TenRa += PhanTu[I];
        }
    }

    if (TenRa.empty() || SeriRa.empty()) return false;
    if (GiaNhapRa < 0 || GiaBanRa < 0) return false;
    return true;
}

// File ghi lai ten cac file lo hang da nhap (duoi .log nen khong bi liet ke nhu file lo hang)
static const string THU_MUC_NHAP_HANG = "NhapHang";
static const string FILE_DANH_SACH_DA_NHAP = "NhapHang/DaNhap.log";

static set<string> DocDanhSachFileDaNhap() {
    set<string> DaNhap;
    ifstream FileDoc(FILE_DANH_SACH_DA_NHAP);
    string Dong;
    while (getline(FileDoc, Dong)) {
        Dong = CatKhoangTrang(Dong);
        if (!Dong.empty()) DaNhap.insert(Dong);
    }
    return DaNhap;
}

static void GhiNhanFileDaNhap(const string& TenFile) {
    ofstream FileGhi(FILE_DANH_SACH_DA_NHAP, ios::app);
    if (FileGhi.is_open()) FileGhi << TenFile << "\n";
}

void NhapHangLoatTuFile() {
    fs::create_directories(THU_MUC_NHAP_HANG);

    // Chi lay cac file .txt / .csv CHUA duoc nhap
    set<string> DaNhap = DocDanhSachFileDaNhap();
    vector<string> DsFileChuaNhap;
    for (const auto& Entry : fs::directory_iterator(THU_MUC_NHAP_HANG)) {
        if (!Entry.is_regular_file()) continue;
        string Duoi = Entry.path().extension().string();
        if (Duoi != ".txt" && Duoi != ".csv") continue;
        string Ten = Entry.path().filename().string();
        if (DaNhap.count(Ten) == 0) DsFileChuaNhap.push_back(Ten);
    }
    sort(DsFileChuaNhap.begin(), DsFileChuaNhap.end());

    if (DsFileChuaNhap.empty()) {
        ClearScreen();
        VeTieuDeForm("NHẬP HÀNG LOẠT TỪ FILE",
                     "(Đặt file .txt / .csv vào thư mục \"NhapHang\" trước khi nhập)",
                     58);
        InThongBaoForm("Không còn file lô hàng nào chưa nhập trong thư mục \"" + THU_MUC_NHAP_HANG + "\"!", LOAI_GHI_CHU);
        return;
    }

    // Buoc 1: chon file bang nut bam (muc cuoi = Quay lai)
    vector<string> CacMucFile = DsFileChuaNhap;
    CacMucFile.push_back("Quay lại");
    int ChiSoFile = ChonMenu("CHỌN FILE LÔ HÀNG CẦN NHẬP", CacMucFile);
    if (ChiSoFile < 0 || ChiSoFile >= static_cast<int>(DsFileChuaNhap.size())) throw HuyThaoTac();
    string TenFile = DsFileChuaNhap[ChiSoFile];

    // Buoc 2: xac nhan / huy (Huy -> ve menu chinh)
    int ChiSoXacNhan = ChonMenu("NHẬP LÔ HÀNG: " + TenFile, { "Xác nhận", "Hủy" });
    if (ChiSoXacNhan != 0) throw HuyThaoTac();

    ClearScreen();
    VeTieuDeForm("NHẬP HÀNG LOẠT TỪ FILE", "File: " + TenFile, 58);

    string DuongDanFile = THU_MUC_NHAP_HANG + "/" + TenFile;
    ifstream FileDoc(DuongDanFile);
    if (!FileDoc.is_open()) {
        InThongBaoForm("Không thể mở file '" + TenFile + "'!", LOAI_LOI);
        return;
    }

    int SoDongThanhCong = 0, SoDongNhapLai = 0, SoDongLoi = 0, SoDongTrungSeri = 0, SoThuTuDong = 0;
    string Dong;

    cout << "\n";
    InDongTrongKhungForm("KẾT QUẢ NHẬP HÀNG LOẠT", 58, "\033[48;5;236m\033[93;1m");

    while (getline(FileDoc, Dong)) {
        SoThuTuDong++;

        if (Dong.find_first_not_of(" \t\r\n") == string::npos) continue;

        string TenMatHang, SoSeri;
        double GiaNhap = 0, GiaBan = 0;

        if (!TachDong(Dong, TenMatHang, SoSeri, GiaNhap, GiaBan)) {
            InDongTrongKhungForm("[Dòng " + to_string(SoThuTuDong) + "] LỖI ĐỊNH DẠNG: " + Dong,
                                 58, "\033[48;5;236m\033[91m");
            SoDongLoi++;
            continue;
        }

        vector<string> LichSuBan;
        string DuongDanCu;
        TrangThaiSoSeri TrangThai = KiemTraSoSeri(SoSeri, LichSuBan, DuongDanCu);

        if (TrangThai == SERI_CON_TRONG_KHO) {
            InDongTrongKhungForm("[Dòng " + to_string(SoThuTuDong) + "] TRÙNG SỐ SERI '" + SoSeri + "' (còn trong kho) - bỏ qua",
                                 58, "\033[48;5;236m\033[93m");
            SoDongTrungSeri++;
            continue;
        }

        if (LuuMotMatHang(TenMatHang, SoSeri, GiaNhap, GiaBan, LichSuBan, DuongDanCu)) {
            if (TrangThai == SERI_NHAP_LAI) {
                InDongTrongKhungForm("[Dòng " + to_string(SoThuTuDong) + "] NHẬP LẠI: " + TenMatHang + " (Seri: " + SoSeri + ")",
                                     58, "\033[48;5;236m\033[96m");
                SoDongNhapLai++;
            } else {
                InDongTrongKhungForm("[Dòng " + to_string(SoThuTuDong) + "] OK: " + TenMatHang + " (Seri: " + SoSeri + ")",
                                     58, "\033[48;5;236m\033[92m");
                SoDongThanhCong++;
            }
        } else {
            InDongTrongKhungForm("[Dòng " + to_string(SoThuTuDong) + "] Không ghi được file - bỏ qua",
                                 58, "\033[48;5;236m\033[91m");
            SoDongLoi++;
        }
    }
    FileDoc.close();
    GhiNhanFileDaNhap(TenFile);

    cout << "\n";
    InTruongDaNhapForm("Nhập mới",          to_string(SoDongThanhCong) + " thiết bị", 58, 20);
    InTruongDaNhapForm("Nhập lại (đã bán)", to_string(SoDongNhapLai) + " thiết bị", 58, 20);
    InTruongDaNhapForm("Trùng số seri",     to_string(SoDongTrungSeri) + " dòng (bỏ qua)", 58, 20);
    InTruongDaNhapForm("Lỗi định dạng",     to_string(SoDongLoi) + " dòng (bỏ qua)", 58, 20);
}
