#pragma once
#include<string>
#include"DanhSachLienKet.h"
using namespace std;
struct SinhVien {
	string mssv;
	string hoTen;
	double diemGK = 0; // diem gia ky 
	double diemCK = 0; //diem cuoi ky
	int soBuoiCoMat = 0; // so buoi co mat;
	double tongKet = 0; // diem tong ket dung de xep hang (ranking)
	DanhSachLienKet lichSu; //Lich Su Diem Danh 
};
void khoiTaoSinhVien(SinhVien& sv, const string& ma, const string& ten, double gk, double ck);
bool diemDanhSV(SinhVien& sv, int buoi, bool coMat);
bool suaDiemDanhSV(SinhVien& sv, int buoi, bool coMatMoi);
double tinhDiemChuyenCan(const SinhVien& sv);
double tinhDiemTongKet(const SinhVien& sv);
void capNhatThongKeSV(SinhVien& sv);
string xepLoaiHocLuc(const SinhVien& sv);
bool dungTruoc(const SinhVien* a, const SinhVien* b);
void xoaDuLieuSV(SinhVien& sv);
