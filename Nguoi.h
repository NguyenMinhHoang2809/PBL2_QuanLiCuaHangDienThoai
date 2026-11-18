#ifndef NGUOI_H
#define NGUOI_H

#include <string>
using namespace std;

class Nguoi {
protected:
    string ID;
    string MatKhau;
    string HoTen;

    // ----- Chuc nang DUNG CHUNG (lop con goi trong menu cua minh) -----
    void XemThongTinCaNhan();
    void DoiMatKhau();

    // ----- Ham thuan ao: moi lop con cho biet thong tin vai tro -----
    virtual string LayThuMucDuLieu() = 0;
    virtual string LayTenVaiTro() = 0;

public:
    Nguoi();
    Nguoi(const string& Id, const string& Mk, const string& Ten = "");
    virtual ~Nguoi();

    // ----- Getter / Setter -----
    string GetID();
    string GetMatKhau();
    string GetHoTen();
    void SetID(const string& Id);
    void SetMatKhau(const string& Mk);
    void SetHoTen(const string& Ten);

    // ----- Ham thuan ao (Pure Virtual Function) -----
    virtual void HienThiMenu() = 0;
};

#endif // NGUOI_H
