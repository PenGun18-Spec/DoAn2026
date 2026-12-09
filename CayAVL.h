#pragma once
#include <cwchar>
#include "cautruc.h"


// Khoi tao cay AVL ve trang thai rong (`goc = nullptr`, `soLuong = 0`)
void khoiTaoCayAVL(CayAVL& cay);

// Cap phat va khoi tao 1 nut AVL moi luu gia tri `sv` (`chieuCao = 1`, `size = 1`)
NutAVL* taoNutAVL(const SinhVien& sv);

// Lay chieu cao an toan cua nut (nut rong tra ve 0)
int chieuCaoAVL(const NutAVL* nut);

// Lay kich thuoc cay con (`size`) an toan (nut rong tra ve 0)
int kichThuocAVL(const NutAVL* nut);

// Tinh he so can bang = chieuCao(trai) - chieuCao(phai)
int canBangAVL(const NutAVL* nut);

// Cap nhat lai `chieuCao` va `size` cho nut sau khi chen hoac xoay cay
void capNhatThongTinNutAVL(NutAVL* nut);

// Xoay don phai can bang nut khi lech trai (LL)
NutAVL* xoayPhaiAVL(NutAVL* nut);

// Xoay don trai can bang nut khi lech phai (RR)
NutAVL* xoayTraiAVL(NutAVL* nut);

// Chen de quy `sv` theo `ma` (`wcscmp`); cap nhat `daThem` neu them thanh cong
NutAVL* chenNutAVL(NutAVL* goc, const SinhVien& sv, bool& daThem);

// Ham them sinh vien vao `CayAVL` (kiem tra ma rong/trung ma, can bang, tang `soLuong`)
bool themSinhVienAVL(CayAVL& cay, const SinhVien& sv);
// Tim theo MSSV trong cay sap xep theo ma; tra ve nullptr neu khong tim thay.
const SinhVien* timSinhVienAVL(const CayAVL& cay, const wchar_t* ma);

// Tim nut co `ma` nho nhat trong cay con (dung khi xoa nut co 2 con)
NutAVL* timNutNhoNhatAVL(NutAVL* nut);

// Can bang lai 1 nut sau khi xoa va cap nhat `chieuCao` + `size`
NutAVL* canBangSauXoaAVL(NutAVL* nut);

// Xoa de quy nut co khoa `ma` (`wcscmp`); cap nhat `daXoa` neu xoa thanh cong
NutAVL* xoaNutAVL(NutAVL* goc, const wchar_t* ma, bool& daXoa);

// Ham xoa sinh vien khoi `CayAVL` theo `ma` (`wcscmp`), giam `soLuong` neu thanh cong
bool xoaSinhVienAVL(CayAVL& cay, const wchar_t* ma);


// Tim nut co khoa `ma` (`wcscmp`) tren cay AVL; tra ve `nullptr` neu khong thay
NutAVL* timNutAVL(NutAVL* goc, const wchar_t* ma);

// Sua sinh vien theo `maCu`:
// - Neu `maMoi` khac `maCu` va da ton tai tren cay -> tra ve `false` (khong cho sua trung).
// cap nha lai cay neu doi ma 
bool suaSinhVienAVL(CayAVL& cay, const wchar_t* maCu, const wchar_t* maMoi, const wchar_t* tenMoi, const wchar_t* lopMoi);

// Giai phong toan bo nut va dua `CayAVL` ve trang thai rong.
void giaiPhongNutAVL(NutAVL* goc);
void giaiPhongCayAVL(CayAVL& cay);
