#include "SinhVien.h"

// Sao chep chuoi `wchar_t` an toan va luon ket thuc bang ky tu null `L'\0'`.
static void ganChuoiRongAnToan(wchar_t dich[MAX_CHU], const wchar_t* nguon) {
	if (dich == nullptr) {
		return;
	}
	if (nguon == nullptr) {
		dich[0] = L'\0';
		return;
	}
	wcsncpy(dich, nguon, MAX_CHU - 1);
	dich[MAX_CHU - 1] = L'\0';
}

// Tinh lai `diemChuyenCan` (thang 10) va `diem` tong ket:
// - Chuyen can (20%) + Giua ky (30%) + Cuoi ky (50%).
// - Neu `tongSoBuoi <= 0` thi `diemChuyenCan = 0.0` de tranh chia cho 0.
void tinhLaiDiemSinhVien(SinhVien& sv) {
	if (sv.tongSoBuoi > 0) {
		if (sv.soBuoiCoMat < 0) {
			sv.soBuoiCoMat = 0;
		}
		if (sv.soBuoiCoMat > sv.tongSoBuoi) {
			sv.soBuoiCoMat = sv.tongSoBuoi;
		}
		sv.diemChuyenCan = ((double)sv.soBuoiCoMat * 10.0) / (double)sv.tongSoBuoi;
	}
	else {
		sv.diemChuyenCan = 0.0;
	}

	sv.diem = sv.diemChuyenCan * 0.2 + sv.diemGiuaKy * 0.3 + sv.diemCuoiKy * 0.5;
}

// Khoi tao day du cac truong cho `SinhVien` theo struct chung cua nhom
// va dong bo ngay `diemChuyenCan` + `diem` sau khi khoi tao.
void khoiTaoSinhVien(SinhVien& sv, const wchar_t* ma, const wchar_t* hoTen,
	const wchar_t* maLop, double diemGiuaKy, double diemCuoiKy,
	int soBuoiCoMat, int tongSoBuoi) {
	ganChuoiRongAnToan(sv.ma, ma);
	ganChuoiRongAnToan(sv.hoTen, hoTen);
	ganChuoiRongAnToan(sv.maLop, maLop);
	sv.soBuoiCoMat = soBuoiCoMat;
	sv.tongSoBuoi = tongSoBuoi;
	sv.diemGiuaKy = diemGiuaKy;
	sv.diemCuoiKy = diemCuoiKy;
	sv.diemChuyenCan = 0.0;
	sv.diem = 0.0;
	tinhLaiDiemSinhVien(sv);
}

// Cap nhat cac truong du lieu cua sinh vien (giu nguyen `sv.ma` khi sua tai cho)
// roi tinh lai diem chuyen can va diem tong ket.
void capNhatThongTinSinhVien(SinhVien& sv, const wchar_t* hoTen,
	const wchar_t* maLop, double diemGiuaKy,
	double diemCuoiKy, int soBuoiCoMat, int tongSoBuoi) {
	ganChuoiRongAnToan(sv.hoTen, hoTen);
	ganChuoiRongAnToan(sv.maLop, maLop);
	sv.diemGiuaKy = diemGiuaKy;
	sv.diemCuoiKy = diemCuoiKy;
	sv.soBuoiCoMat = soBuoiCoMat;
	sv.tongSoBuoi = tongSoBuoi;
	tinhLaiDiemSinhVien(sv);
}

// So sanh 2 sinh vien theo diem tong ket (lam tron 2 chu so thap phan),
// neu bang diem thi xet `ma` tang dan theo `wcscmp`.
bool dungTruocSinhVien(const SinhVien& a, const SinhVien& b) {
	int diemA = (int)(a.diem * 100.0 + 0.5);
	int diemB = (int)(b.diem * 100.0 + 0.5);
	if (diemA != diemB) {
		return diemA > diemB;
	}
	return wcscmp(a.ma, b.ma) < 0;
}

// Dua cac truong trong `SinhVien` ve trang thai rong/0 an toan.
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