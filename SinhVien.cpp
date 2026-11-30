#include"SinhVien.h"

// Gan thong tin ban dau va cap nhat thong ke cho sinh vien
void khoiTaoSinhVien(SinhVien& sv, const string& ma, const string& ten, double gk, double ck) {
	sv.mssv = ma;
	sv.hoTen = ten;
	sv.diemGK = gk;
	sv.diemCK = ck;
	capNhatThongKeSV(sv);
}

// Them 1 buoi diem danh cho sinh vien, neu thanh cong thi cap nhat lai thong ke
bool diemDanhSV(SinhVien& sv, int buoi, bool coMat) {
	bool hopLe = themBuoi(sv.lichSu, buoi, coMat);
	if (hopLe) {
		capNhatThongKeSV(sv);
	}
	return hopLe;
}

// Sua trang thai co mat/vang cua 1 buoi da ton tai, neu thanh cong thi cap nhat lai thong ke
bool suaDiemDanhSV(SinhVien& sv, int buoi, bool coMatMoi) {
	bool daCapNhat = capNhatBuoi(sv.lichSu, buoi, coMatMoi);
	if (daCapNhat) {
		capNhatThongKeSV(sv);
	}
	return daCapNhat;
}

// Quy doi ty le chuyen can (%) sang thang diem 10
double tinhDiemChuyenCan(const SinhVien& sv) {
	return tinhPhanTram(sv.lichSu) / 10.0;
}
// Tinh diem tong ket dua tren chuyen can (20%), giua ky (30%), cuoi ky (50%)
double tinhDiemTongKet(const SinhVien& sv) {
	double cc = tinhDiemChuyenCan(sv);
	return cc * 0.2 + sv.diemGK * 0.3 + sv.diemCK * 0.5;
}

// Dong bo so buoi co mat va diem tong ket theo du lieu hien tai cua sinh vien
void capNhatThongKeSV(SinhVien& sv) {
	sv.soBuoiCoMat = demSoCoMat(sv.lichSu);
	sv.tongKet = tinhDiemTongKet(sv);
}

// Xep loai hoc luc theo diem tong ket
string xepLoaiHocLuc(const SinhVien& sv) {
	if (sv.tongKet >= 8.5) {
		return "Gioi";
	}
	if (sv.tongKet >= 7.0) {
		return "Kha";
	}
	if (sv.tongKet >= 5.5) {
		return "Trung binh";
	}
	if (sv.tongKet >= 4.0) {
		return "Yeu";
	}
	return "Kem";
}

// So sanh xep hang: tong ket cao hon dung truoc, bang diem thi mssv nho hon dung truoc
bool dungTruoc(const SinhVien* a, const SinhVien* b) {
	int tongKetA = (int)(a->tongKet * 100 + 0.5);
	int tongKetB = (int)(b->tongKet * 100 + 0.5);
	if (tongKetA != tongKetB) {
		return tongKetA > tongKetB;
	}
	return a->mssv < b->mssv;
}
// Giai phong danh sach lien ket diem danh va reset cac gia tri thong ke
void xoaDuLieuSV(SinhVien& sv) {
	xoaTatCa(sv.lichSu);
	sv.soBuoiCoMat = 0;
	sv.tongKet = 0;
}