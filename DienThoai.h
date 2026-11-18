#ifndef DIENTHOAI_H
#define DIENTHOAI_H

#include "MatHang.h"
using namespace std;

class DienThoai : public MatHang {
public:
    DienThoai();
    DienThoai(string MaSP, string TenSP, double GiaNhap, double GiaBan);
    ~DienThoai() override;

    void HienThiThongTin() override;
};

#endif // DIENTHOAI_H
