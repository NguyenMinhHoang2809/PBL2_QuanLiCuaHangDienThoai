#include "DienThoai.h"
#include <iostream>

using namespace std;

DienThoai::DienThoai() : MatHang() {}

DienThoai::DienThoai(string MaSP, string TenSP, double GiaNhap, double GiaBan)
    : MatHang(MaSP, TenSP, GiaNhap, GiaBan) {}

DienThoai::~DienThoai() {}

void DienThoai::HienThiThongTin() {
    MatHang::HienThiThongTin();
    cout << "Loai SP : Dien Thoai\n";
}
