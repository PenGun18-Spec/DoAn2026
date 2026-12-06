#pragma once
#include <cwchar>
#include "common.h" // Doi thanh ten file .h khai bao struct chung cua nhom

// ============================================================================
// File: SinhVien.h
// Muc dich:
//   - Dinh nghia cac ham thao tac tren thuc the `SinhVien` theo struct chung
//     cua nhom (su dung `wchar_t` cho Win32/Unicode).
//   - Chi su dung cay AVL cho chuc nang them / xoa / sua sinh vien theo yeu
//     cau mon hoc, khong gan them DanhSachLienKet hay cau truc khac vao SinhVien.
// ============================================================================

// Khoi tao sinh vien moi va tinh san diem chuyen can, diem tong ket
void khoiTaoSinhVien(SinhVien& sv, const wchar_t* ma, const wchar_t* hoTen,
    const wchar_t* maLop, double diemGiuaKy, double diemCuoiKy,
    int soBuoiCoMat = 0, int tongSoBuoi = 0);

// Cap nhat lai `diemChuyenCan` va `diem` (tong ket) khi doi diem hoac so buoi
void tinhLaiDiemSinhVien(SinhVien& sv);

// Cap nhat thong tin sinh vien (ho ten, ma lop, diem, so buoi) khi sua tren cay AVL
void capNhatThongTinSinhVien(SinhVien& sv, const wchar_t* hoTen,
    const wchar_t* maLop, double diemGiuaKy,
    double diemCuoiKy, int soBuoiCoMat, int tongSoBuoi);

// So sanh thu tu xep hang giua 2 sinh vien (diem cao hon truoc; bang diem thi ma nho hon truoc)
bool dungTruocSinhVien(const SinhVien& a, const SinhVien& b);

// Reset du lieu trong `SinhVien` ve trang thai an toan khi can huy/xoa
void xoaDuLieuSinhVien(SinhVien& sv);