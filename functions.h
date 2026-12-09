#pragma once

#include "common.h"

#include <stddef.h>

// Dieu phoi hanh dong nut bam
void XuLyLenhNut(WORD id, WORD thongBao);

// Cac ham dung chung va giao dien
void KhoiTaoThuVien();
HFONT TaoFont();
void DatFont(HWND h);
HWND TaoNhan(HWND cha, const wchar_t* chu, int x, int y, int rong);
HWND TaoO(HWND cha, int id, int x, int y, int rong);
HWND TaoNut(HWND cha, int id, const wchar_t* chu, int x, int y, int rong);
HWND TaoBang(HWND cha, int id, const wchar_t* cot0, const wchar_t* cot1,
             const wchar_t* cot2, const wchar_t* cot3, const wchar_t* cot4,
             const wchar_t* cot5, const wchar_t* cot6, int y);
void DocO(HWND o, wchar_t* ketQua);
void DatChuoi(HWND o, const wchar_t* chu);
int LaySo(HWND o);
void ChonO(HWND o);
void ThemDong(HWND bang, const wchar_t* cot0, const wchar_t* cot1,
              const wchar_t* cot2, const wchar_t* cot3);
void XoaBang(HWND bang);
void XoaDongTheoMa(HWND bang, const wchar_t* ma);
SYSTEMTIME LayNgay(HWND chonNgay);
bool DangChon(HWND hopKiem);
int HoiXacNhan(const wchar_t* chu);
void ThongBao(const wchar_t* chu);
void CanhBao(const wchar_t* chu);
void CanGiuaCuaSo(HWND h);

// Khoi tao va cac ham du lieu
void KhoiTaoDuLieu();
extern CayAVL caySinhVien;
void ThemSinhVien();
void XoaSinhVien();
void SuaSinhVien();
void TraCuuHangSinhVien();
void LuuDiemDanh();
void CapNhatDiem();
void NapBangDiemSo();
void CapNhatDiemTongKet(SinhVien* sv);
void DongBoLienKet(const SinhVien* sv);
void XemXepHang();

// Danh sach dac
void KhoiTaoDanhSachDac(DanhSachDac* d);
int ThemDac(DanhSachDac* d, const SinhVien* sv);
int TimDac(DanhSachDac* d, const wchar_t* ma);
int XoaDac(DanhSachDac* d, const wchar_t* ma);

// Danh sach lien ket
void KhoiTaoDanhSachLienKet(DanhSachLienKet* d);
int ThemLienKet(DanhSachLienKet* d, const SinhVien* sv);
NutLienKet* TimLienKet(DanhSachLienKet* d, const wchar_t* ma);
int XoaLienKet(DanhSachLienKet* d, const wchar_t* ma);
void XoaToanBoLienKet(DanhSachLienKet* d);

// Cay AVL va order-statistic tree
void KhoiTaoCay(CayAVL* c);
int ChieuCao(NutAVL* n);
int LaySize(NutAVL* n);
void CapNhat(NutAVL* n);
NutAVL* XoayTrai(NutAVL* n);
NutAVL* XoayPhai(NutAVL* n);
NutAVL* CanBang(NutAVL* p);
int SoSanh(const SinhVien* a, const SinhVien* b);
NutAVL* ChenNut(NutAVL* p, const SinhVien* sv);
NutAVL* TimNut(NutAVL* p, const wchar_t* ma);
NutAVL* NutNhoNhat(NutAVL* p);
int ThemCay(CayAVL* c, const SinhVien* sv);
int ThemCayTheoMa(CayAVL* c, const CayAVL* cayTheoMa, const SinhVien* sv);
int TimCay(CayAVL* c, const wchar_t* ma);
int XoaCay(CayAVL* c, const wchar_t* ma);
int XoaCayTheoSinhVien(CayAVL* c, const SinhVien* sv);
int CapNhatCay(CayAVL* c, const SinhVien* svCu, const SinhVien* svMoi);
int CapNhatCayTheoMa(CayAVL* c, const CayAVL* cayTheoMa,
                     const SinhVien* svCu, const SinhVien* svMoi);
void XoaToanBoCay(CayAVL* c);
NutAVL* Select(CayAVL* c, int k);
int Rank(CayAVL* c, const SinhVien* sv);

// Lich su diem danh
void KhoiTaoLichSu(LichSuDiemDanh* l);
int DaDiemDanh(LichSuDiemDanh* l, const wchar_t* ma, int ngay, int thang, int nam);
int ThemBanGhi(LichSuDiemDanh* l, const wchar_t* ma, int ngay, int thang, int nam, int coMat);
int DemTongBuoiCuaLop(LichSuDiemDanh* l);
int DemBuoiCoMatCuaSV(LichSuDiemDanh* l, const wchar_t* ma);
int XoaBanGhiCuaSV(LichSuDiemDanh* l, const wchar_t* ma);

// File du lieu va bao cao
void LuuFile();
void DocFile();
void XuatBaoCao();

// Dang nhap va tai khoan
bool HienDangNhap(HINSTANCE hInstance);
bool DangNhapLaQuanTri();
bool DangNhapLaSinhVien();
void DangXuat();
bool TaoTaiKhoanChoAdmin(const wchar_t* ten, const wchar_t* matKhau,
                         const wchar_t* xacNhan, VaiTroTaiKhoan vaiTro,
                         wchar_t* loi, size_t kichThuocLoi);
bool XacThucTaiKhoan(const wchar_t* ten, const wchar_t* matKhau,
                     VaiTroTaiKhoan* vaiTro);
bool XacThucQuanTri(const wchar_t* ten, const wchar_t* matKhau);
