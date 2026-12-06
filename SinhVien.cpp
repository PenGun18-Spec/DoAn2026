#include "SinhVien.h"

// Copy chuoi `wchar_t` an toan vao mang co kich thuoc `MAX_CHU` (chong tran bo nho)
static void ganChuoiAnToan(wchar_t dich[MAX_CHU], const wchar_t* nguon) {
    if (dich == nullptr) {
        return;
    }
    if (nguon == nullptr) {
        dich[0] = L'\0';
        return;
    }
    wcsncpy_s(dich, MAX_CHU, nguon, _TRUNCATE);
}

// Gan ma, ho ten, ma lop va khoi tao mac dinh diem / so buoi ve 0
void khoiTaoSinhVien(SinhVien& sv, const wchar_t* ma, const wchar_t* hoTen,
    const wchar_t* maLop) {
    ganChuoiAnToan(sv.ma, ma);
    ganChuoiAnToan(sv.hoTen, hoTen);
    ganChuoiAnToan(sv.maLop, maLop);
    sv.soBuoiCoMat = 0;
    sv.tongSoBuoi = 0;
    sv.diemGiuaKy = 0.0;
    sv.diemCuoiKy = 0.0;
    sv.diemChuyenCan = 0.0;
    sv.diem = 0.0;
}

// Xoa sach du lieu cua `SinhVien` khi reset o nhap hoac huy ban ghi tam
void xoaDuLieuSinhVien(SinhVien& sv) {
    sv.ma[0] = L'\0';
    sv.hoTen[0] = L'\0';
    sv.maLop[0] = L'\0';
    sv.soBuoiCoMat = 0;
    sv.tongSoBuoi = 0;
    sv.diemGiuaKy = 0.0;
    sv.diemCuoiKy = 0.0;
    sv.diemChuyenCan = 0.0;
    sv.diem = 0.0;
}