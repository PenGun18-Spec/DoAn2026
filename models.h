#pragma once

// Cac kieu du lieu cua ung dung
const int MAX_CHU = 100;

enum class VaiTroTaiKhoan {
    QuanTri,
    GiangVien,
    SinhVien
};

struct SinhVien {
    wchar_t ma[MAX_CHU];
    wchar_t hoTen[MAX_CHU];
    wchar_t maLop[MAX_CHU];
    int soBuoiCoMat;
    int tongSoBuoi;
    double diemGiuaKy;
    double diemCuoiKy;
    double diemChuyenCan;
    double diem;
};

const int MAX_SINH_VIEN = 100;

struct DanhSachDac {
    SinhVien ds[MAX_SINH_VIEN];
    int soLuong;
};

struct NutLienKet {
    SinhVien sv;
    NutLienKet* next;
};

struct DanhSachLienKet {
    NutLienKet* dau;
    int soLuong;
};

struct NutAVL {
    SinhVien sv;
    int chieuCao;
    int size;
    NutAVL* trai;
    NutAVL* phai;
};

struct CayAVL {
    NutAVL* goc;
    int soLuong;
};

const int MAX_DIEM_DANH = 1000;

struct BanGhiDiemDanh {
    wchar_t ma[MAX_CHU];
    int ngay;
    int thang;
    int nam;
    int coMat;
};

struct LichSuDiemDanh {
    BanGhiDiemDanh ds[MAX_DIEM_DANH];
    int soLuong;
};
