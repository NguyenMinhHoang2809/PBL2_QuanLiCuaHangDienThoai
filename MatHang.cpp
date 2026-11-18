#include "MatHang.h"
#include <iostream>

using namespace std;

MatHang::MatHang() : MaSP(""), TenSP(""), GiaNhap(0), GiaBan(0) {}

MatHang::MatHang(string MaSP, string TenSP, double GiaNhap, double GiaBan)
    : MaSP(MaSP), TenSP(TenSP), GiaNhap(GiaNhap), GiaBan(GiaBan) {}

MatHang::~MatHang() {}

// ----- Getter -----
string MatHang::GetMaSP() { return MaSP; }
string MatHang::GetTenSP() { return TenSP; }
double MatHang::GetGiaNhap() { return GiaNhap; }
double MatHang::GetGiaBan() { return GiaBan; }

// ----- Setter -----
void MatHang::SetMaSP(string MaSP) { this->MaSP = MaSP; }
void MatHang::SetTenSP(string TenSP) { this->TenSP = TenSP; }
void MatHang::SetGiaNhap(double GiaNhap) { this->GiaNhap = GiaNhap; }
void MatHang::SetGiaBan(double GiaBan) { this->GiaBan = GiaBan; }

void MatHang::HienThiThongTin() {
    cout << "Ma SP   : " << MaSP << "\n";
    cout << "Ten SP  : " << TenSP << "\n";
    cout << "Gia Nhap: " << GiaNhap << "\n";
    cout << "Gia Ban : " << GiaBan << "\n";
}
