#pragma once
#include <cwchar>
#include "common.h"

// Khoi tao thong tin sinh vien moi truoc khi them vao cay AVL
void khoiTaoSinhVien(SinhVien& sv, const wchar_t* ma, const wchar_t* hoTen,
    const wchar_t* maLop);

// Dua cac truong trong `SinhVien` ve trang thai rong hoac 0 an toan
void xoaDuLieuSinhVien(SinhVien& sv);