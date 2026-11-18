#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

const char* const MAT_KHAU_DA_XOA = "__DELETED_ACCOUNT__";

void TaoAccount(string VaiTroNguoiTao);

bool DocThongTinTaiKhoan(const string& ThuMuc, const string& Id,
                         string& MatKhauRa, string& HoTenRa);

string LayHoTenTaiKhoan(const string& ThuMuc, const string& Id);

string DangNhap(string& IdOut);

#endif // ACCOUNT_H
