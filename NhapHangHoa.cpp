#include "NhapHangHoa.h"
#include "TienIch.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <vector>
#include <system_error>

using namespace std;
namespace fs = std::filesystem;

// ------------------------------------------------------------
// Trang thai cua 1 So Seri khi chuan bi nhap vao kho:
//   SERI_MOI        : chua tung co trong DataMatHang -> nhap moi binh thuong
//   SERI_NHAP_LAI   : da co nhung may DA BAN -> cho phep NHAP LAI (ghi de
//                     thanh "Chua Ban", giu lich su ban cu trong file,
//                     cac hoa don trong DataHoaDon KHONG bi dong cham)
//   SERI_CON_TRONG_KHO : da co va may CHUA BAN (dang nam trong kho) -> chan
// ------------------------------------------------------------
enum TrangThaiSoSeri { SERI_MOI, SERI_NHAP_LAI, SERI_CON_TRONG_KHO };

static string catKhoangTrang(const string& s) {
    size_t dau = s.find_first_not_of(" \t\r\n");
    if (dau == string::npos) return "";
    size_t cuoi = s.find_last_not_of(" \t\r\n");
    return s.substr(dau, cuoi - dau + 1);
}

// ------------------------------------------------------------
// kiemTraSoSeri(): xac dinh trang thai cua So Seri. Neu la SERI_NHAP_LAI,
// tra ve qua `lichSuBanRa` toan bo lich su ban cua may (cac dong "Lich
// Su Ban:" da co + lan ban gan nhat lay tu "Ma Khach Hang Da Mua" va
// "Gia Ban" hien tai), va `duongDanCuRa` la file cu de xu ly khi ghi.
// ------------------------------------------------------------
static TrangThaiSoSeri kiemTraSoSeri(const string& soSeri, vector<string>& lichSuBanRa,
                                     string& duongDanCuRa) {
    lichSuBanRa.clear();
    duongDanCuRa = layDuongDanMatHangTheoSoSeri(soSeri);
    if (duongDanCuRa.empty()) return SERI_MOI;

    ifstream fileDoc(duongDanCuRa);
    if (!fileDoc.is_open()) return SERI_CON_TRONG_KHO; // Khong doc duoc -> an toan: chan

    string dong, tinhTrang, maKhachHang, giaBanCu;
    while (getline(fileDoc, dong)) {
        size_t viTriHaiCham = dong.find(':');
        string giaTri = (viTriHaiCham == string::npos) ? "" : catKhoangTrang(dong.substr(viTriHaiCham + 1));

        if (dong.rfind("Tinh Trang:", 0) == 0)                 tinhTrang = giaTri;
        else if (dong.rfind("Ma Khach Hang Da Mua:", 0) == 0)  maKhachHang = giaTri;
        else if (dong.rfind("Gia Ban:", 0) == 0)               giaBanCu = giaTri;
        else if (dong.rfind("Lich Su Ban:", 0) == 0) {
            if (!giaTri.empty()) lichSuBanRa.push_back(giaTri);
        }
    }
    fileDoc.close();

    if (tinhTrang != "Da Ban") {
        lichSuBanRa.clear();
        return SERI_CON_TRONG_KHO;
    }

    // Luu lai lan ban gan nhat vao lich su truoc khi reset ve "Chua Ban"
    if (!maKhachHang.empty()) {
        lichSuBanRa.push_back(maKhachHang + "; " + (giaBanCu.empty() ? "0" : giaBanCu));
    }
    return SERI_NHAP_LAI;
}

// ------------------------------------------------------------
// luuMotMatHang(): ghi 1 thiet bi ra file theo dung dinh dang chuan cua
// he thong (trang thai "Chua Ban"), kem cac dong "Lich Su Ban:" (neu la
// may nhap lai). Neu `duongDanCu` khac file moi (vd: nhap lai voi ten
// mat hang khac -> thu muc khac), xoa file cu de So Seri van DUY NHAT.
// ------------------------------------------------------------
static bool luuMotMatHang(const string& tenMatHang, const string& soSeri,
                           double giaNhap, double giaBan,
                           const vector<string>& lichSuBan = {},
                           const string& duongDanCu = "") {
    string thuMucCon = "DataMatHang/" + chuanHoaTenThuMuc(tenMatHang);
    string tenFile = thuMucCon + "/" + soSeri + ".txt";

    fs::create_directories(thuMucCon);
    ofstream file(tenFile, ios::trunc);
    if (!file.is_open()) return false;

    file << "Ten Mat Hang: " << tenMatHang << "\n";
    file << "So Seri: " << soSeri << "\n";
    file << fixed << setprecision(0);
    file << "Gia Nhap: " << giaNhap << "\n";
    file << "Gia Ban: " << giaBan << "\n";
    file << "Tinh Trang: Chua Ban\n";
    file << "Ma Khach Hang Da Mua: \n";
    for (const string& ls : lichSuBan) {
        file << "Lich Su Ban: " << ls << "\n";
    }
    file.close();

    // Nhap lai vao thu muc khac -> xoa file cu (dung fs::equivalent de
    // khong xoa nham chinh file vua ghi khi chi khac hoa/thuong tren Windows)
    if (!duongDanCu.empty()) {
        error_code ec;
        if (fs::exists(duongDanCu, ec) && !fs::equivalent(duongDanCu, tenFile, ec)) {
            fs::path thuMucCu = fs::path(duongDanCu).parent_path();
            fs::remove(duongDanCu, ec);
            if (fs::exists(thuMucCu, ec) && fs::is_empty(thuMucCu, ec)) {
                fs::remove(thuMucCu, ec);
            }
        }
    }
    return true;
}

// ------------------------------------------------------------
// TaoMatHang: Hien thi khung Form phang can giua man hinh voi tieu de
// "NHẬP HÀNG HÓA MỚI", nhan tieng Viet co dau thang hang doc.
//   - So Seri moi             -> nhap moi.
//   - So Seri cua may DA BAN  -> NHAP LAI (ghi de "Chua Ban"), hoa don va
//                                khach hang da mua truoc day giu nguyen.
//   - So Seri dang CON TRONG KHO -> bao loi trung.
// ------------------------------------------------------------
void TaoMatHang() {
    clearScreen();
    veTieuDeForm("NHẬP HÀNG HÓA MỚI",
                 "(Điền đầy đủ thông tin thiết bị để lưu vào kho)",
                 58);

    string TenMatHang = nhapChuoiForm("Nhập tên mặt hàng", "", false, 58, 20);
    string SoSeri     = nhapChuoiForm("Số seri", "", false, 58, 20);

    vector<string> lichSuBan;
    string duongDanCu;
    TrangThaiSoSeri trangThai = kiemTraSoSeri(SoSeri, lichSuBan, duongDanCu);

    if (trangThai == SERI_CON_TRONG_KHO) {
        cout << "\n";
        inThongBaoForm("Số seri này đã tồn tại và đang còn trong kho (chưa bán)!", LOAI_LOI);
        return;
    }
    if (trangThai == SERI_NHAP_LAI) {
        inThongBaoForm("Máy này đã bán trước đây -> sẽ NHẬP LẠI vào kho (giữ nguyên hóa đơn cũ)", LOAI_GHI_CHU);
    }

    double GiaNhap = nhapSoThucKhongAm("Giá nhập (Triệu VNĐ)");
    double GiaBan  = nhapSoThucKhongAm("Giá bán (Triệu VNĐ)");

    if (!luuMotMatHang(TenMatHang, SoSeri, GiaNhap, GiaBan, lichSuBan, duongDanCu)) {
        cout << "\n";
        inThongBaoForm("Không thể ghi file mặt hàng!", LOAI_LOI);
        return;
    }

    cout << "\n";
    if (trangThai == SERI_NHAP_LAI) {
        inThongBaoForm("Đã nhập lại mặt hàng thành công! (Lịch sử hóa đơn cũ được giữ nguyên)", LOAI_THANH_CONG);
    } else {
        inThongBaoForm("Đã lưu mặt hàng thành công!", LOAI_THANH_CONG);
    }
}

// ------------------------------------------------------------
// tachDong(): tach 1 dong trong file lo hang thanh 4 thanh phan.
// ------------------------------------------------------------
static bool tachDong(const string& dong, string& tenRa, string& seriRa,
                      double& giaNhapRa, double& giaBanRa) {
    string phanConLai = dong;

    while (!phanConLai.empty() &&
           (phanConLai.back() == '\r' || phanConLai.back() == '\n')) {
        phanConLai.pop_back();
    }
    if (phanConLai.empty()) return false;

    vector<string> phanTu;

    if (phanConLai.find(',') != string::npos) {
        stringstream ss(phanConLai);
        string o;
        while (getline(ss, o, ',')) {
            size_t dau = o.find_first_not_of(" \t");
            size_t cuoi = o.find_last_not_of(" \t");
            phanTu.push_back(dau == string::npos ? "" : o.substr(dau, cuoi - dau + 1));
        }
        if (phanTu.size() < 4) return false;

        tenRa = phanTu[0];
        seriRa = phanTu[1];
        try {
            giaNhapRa = stod(phanTu[2]);
            giaBanRa = stod(phanTu[3]);
        } catch (...) { return false; }
    } else {
        stringstream ss(phanConLai);
        string o;
        while (ss >> o) phanTu.push_back(o);
        if (phanTu.size() < 4) return false;

        size_t n = phanTu.size();
        seriRa = phanTu[n - 3];
        try {
            giaNhapRa = stod(phanTu[n - 2]);
            giaBanRa = stod(phanTu[n - 1]);
        } catch (...) { return false; }

        tenRa = "";
        for (size_t i = 0; i + 3 < n; ++i) {
            if (!tenRa.empty()) tenRa += " ";
            tenRa += phanTu[i];
        }
    }

    if (tenRa.empty() || seriRa.empty()) return false;
    if (giaNhapRa < 0 || giaBanRa < 0) return false;
    return true;
}

// ------------------------------------------------------------
// NhapHangLoatTuFile(): doc 1 file .txt/.csv chua nhieu thiet bi, nhap
// tat ca vao kho trong 1 lan voi giao dien Form phang can giua.
// May DA BAN trong lo hang (trung So Seri cu) duoc NHAP LAI nhu TaoMatHang.
// ------------------------------------------------------------
void NhapHangLoatTuFile() {
    clearScreen();
    string thuMucNhapHang = "NhapHang";
    fs::create_directories(thuMucNhapHang);

    veTieuDeForm("NHẬP HÀNG LOẠT TỪ FILE",
                 "(Đặt file .txt / .csv vào thư mục \"NhapHang\" trước khi nhập)",
                 58);

    inDongTrongKhungForm("Các file dữ liệu hiện có trong thư mục \"" + thuMucNhapHang + "\":",
                         58, "\033[48;5;236m\033[93;1m");

    int demFile = 0;
    for (const auto& entry : fs::directory_iterator(thuMucNhapHang)) {
        if (!entry.is_regular_file()) continue;
        string duoi = entry.path().extension().string();
        if (duoi == ".txt" || duoi == ".csv") {
            inDongTrongKhungForm("  • " + entry.path().filename().string(), 58);
            demFile++;
        }
    }
    if (demFile == 0) {
        cout << "\n";
        inThongBaoForm("Không tìm thấy file .txt/.csv nào trong thư mục \"" + thuMucNhapHang + "\"!", LOAI_LOI);
        return;
    }

    cout << "\n";
    string tenFile = nhapChuoiForm("Nhập tên file lô hàng", "", false, 58, 22);
    string duongDanFile = thuMucNhapHang + "/" + tenFile;

    if (!fs::exists(duongDanFile)) {
        cout << "\n";
        inThongBaoForm("Không tìm thấy file '" + tenFile + "' trong thư mục \"" + thuMucNhapHang + "\"!", LOAI_LOI);
        return;
    }

    ifstream fileDoc(duongDanFile);
    if (!fileDoc.is_open()) {
        cout << "\n";
        inThongBaoForm("Không thể mở file '" + tenFile + "'!", LOAI_LOI);
        return;
    }

    int soDongThanhCong = 0, soDongNhapLai = 0, soDongLoi = 0, soDongTrungSeri = 0, soThuTuDong = 0;
    string dong;

    cout << "\n";
    inDongTrongKhungForm("KẾT QUẢ NHẬP HÀNG LOẠT", 58, "\033[48;5;236m\033[93;1m");

    while (getline(fileDoc, dong)) {
        soThuTuDong++;

        if (dong.find_first_not_of(" \t\r\n") == string::npos) continue;

        string tenMatHang, soSeri;
        double giaNhap = 0, giaBan = 0;

        if (!tachDong(dong, tenMatHang, soSeri, giaNhap, giaBan)) {
            inDongTrongKhungForm("[Dòng " + to_string(soThuTuDong) + "] LỖI ĐỊNH DẠNG: " + dong,
                                 58, "\033[48;5;236m\033[91m");
            soDongLoi++;
            continue;
        }

        vector<string> lichSuBan;
        string duongDanCu;
        TrangThaiSoSeri trangThai = kiemTraSoSeri(soSeri, lichSuBan, duongDanCu);

        if (trangThai == SERI_CON_TRONG_KHO) {
            inDongTrongKhungForm("[Dòng " + to_string(soThuTuDong) + "] TRÙNG SỐ SERI '" + soSeri + "' (còn trong kho) - bỏ qua",
                                 58, "\033[48;5;236m\033[93m");
            soDongTrungSeri++;
            continue;
        }

        if (luuMotMatHang(tenMatHang, soSeri, giaNhap, giaBan, lichSuBan, duongDanCu)) {
            if (trangThai == SERI_NHAP_LAI) {
                inDongTrongKhungForm("[Dòng " + to_string(soThuTuDong) + "] NHẬP LẠI: " + tenMatHang + " (Seri: " + soSeri + ")",
                                     58, "\033[48;5;236m\033[96m");
                soDongNhapLai++;
            } else {
                inDongTrongKhungForm("[Dòng " + to_string(soThuTuDong) + "] OK: " + tenMatHang + " (Seri: " + soSeri + ")",
                                     58, "\033[48;5;236m\033[92m");
                soDongThanhCong++;
            }
        } else {
            inDongTrongKhungForm("[Dòng " + to_string(soThuTuDong) + "] Không ghi được file - bỏ qua",
                                 58, "\033[48;5;236m\033[91m");
            soDongLoi++;
        }
    }
    fileDoc.close();

    cout << "\n";
    inTruongDaNhapForm("Nhập mới",          to_string(soDongThanhCong) + " thiết bị", 58, 20);
    inTruongDaNhapForm("Nhập lại (đã bán)", to_string(soDongNhapLai) + " thiết bị", 58, 20);
    inTruongDaNhapForm("Trùng số seri",     to_string(soDongTrungSeri) + " dòng (bỏ qua)", 58, 20);
    inTruongDaNhapForm("Lỗi định dạng",     to_string(soDongLoi) + " dòng (bỏ qua)", 58, 20);
}
