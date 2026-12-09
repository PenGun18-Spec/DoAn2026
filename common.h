#pragma once

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include "models.h"

// Khai bao Common Controls 6.0 (de nut va bang co giao dien hien dai)
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// ===== ID cua cac control =====
const int IDC_TAB = 100;

const int IDC_MA_SV = 101;
const int IDC_HO_TEN = 102;
const int IDC_MA_LOP = 103;
const int IDC_BTN_THEM_SV = 104;
const int IDC_BANG_SINH_VIEN = 105;
const int IDC_BTN_XOA_SV = 106;
const int IDC_BTN_SUA_SV = 107;
const int IDC_BTN_LUU_FILE = 108;
const int IDC_BTN_DOC_FILE = 109;

const int IDC_MA_DIEM_DANH = 110;
const int IDC_NGAY_HOC = 111;
const int IDC_CO_MAT = 112;
const int IDC_BTN_LUU_DIEM_DANH = 113;
const int IDC_BANG_DIEM_DANH = 114;

const int IDC_TOP_K_EDIT = 121;
const int IDC_BTN_XEM_TOP_K = 122;
const int IDC_BANG_XEP_HANG = 123;
const int IDC_BTN_XUAT_BAO_CAO = 124;
const int IDC_MA_TRA_CUU_HANG = 125;
const int IDC_BTN_TRA_CUU_HANG = 126;
const int IDC_MA_NHAP_DIEM = 130;
const int IDC_DIEM_GIUA_KY = 131;
const int IDC_DIEM_CUOI_KY = 132;
const int IDC_BTN_CAP_NHAT_DIEM = 133;
const int IDC_BANG_DIEM_SO = 134;
const int IDC_TEN_TAI_KHOAN_MOI = 140;
const int IDC_MAT_KHAU_MOI = 141;
const int IDC_XAC_NHAN_MAT_KHAU_MOI = 142;
const int IDC_BTN_TAO_TAI_KHOAN = 143;
const int IDC_MENU_DANG_XUAT = 150;
const int IDC_BTN_DANG_XUAT = 151;
const int IDC_LOAI_TAI_KHOAN_MOI = 152;

// ===== Bien toan cuc =====
// hInst va gFont dinh nghia trong lib.cpp
extern HINSTANCE hInst;
extern HFONT gFont;

// Cac cua so con, dinh nghia trong Main.cpp
extern HWND cuaSo, tab;
extern HWND trang[5];

extern HWND maSinhVien, hoTen, maLop, bangSinhVien;
extern HWND maDiemDanh, ngayHoc, coMat, bangDiemDanh;
extern HWND topKEdit, bangXepHang, maTraCuuHang;
extern HWND maNhapDiem, diemGiuaKy, diemCuoiKy, bangDiemSo;
extern HWND tenTaiKhoanMoi, matKhauMoi, xacNhanMatKhauMoi;
extern HWND loaiTaiKhoanMoi;
extern bool gNguoiDungLaQuanTri, gNguoiDungLaSinhVien;
