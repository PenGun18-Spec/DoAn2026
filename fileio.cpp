// DA-030: luu va doc du lieu tu file
// Dung file text phan cach bang dau | cho de mo bang Notepad

#include "common.h"
#include "cautruc.h"
#include "fileio.h"

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

// Xoa khoang trang o dau/cuoi mot truong doc tu file bang.
void CatKhoangTrang(wchar_t* chuoi) {
    if (chuoi == NULL) return;

    wchar_t* dau = chuoi;
    while (*dau == L' ' || *dau == L'\t') dau++;
    if (dau != chuoi) {
        size_t doDai = wcslen(dau);
        wmemmove(chuoi, dau, doDai + 1);
    }

    size_t doDai = wcslen(chuoi);
    while (doDai > 0 && (chuoi[doDai - 1] == L' ' || chuoi[doDai - 1] == L'\t' ||
                         chuoi[doDai - 1] == L'\r' || chuoi[doDai - 1] == L'\n')) {
        chuoi[--doDai] = L'\0';
    }
}

int TachTruong(wchar_t* dong, wchar_t** truong, int sucChua) {
    if (!dong || !truong || sucChua <= 0) return 0;

    int soTruong = 0;
    truong[soTruong++] = dong;
    for (wchar_t* p = dong; *p; ++p) {
        if (*p == L'|') {
            *p = L'\0';
            if (soTruong == sucChua) return 0;
            truong[soTruong++] = p + 1;
        }
    }
    for (int i = 0; i < soTruong; ++i) CatKhoangTrang(truong[i]);
    return soTruong;
}

bool DocSoNguyen(const wchar_t* text, int* value) {
    if (!text || !value || !*text) return false;
    wchar_t* end = NULL;
    long parsed = wcstol(text, &end, 10);
    while (end && iswspace(*end)) ++end;
    if (end == text || (end && *end) || parsed < 0 || parsed > 2147483647L) return false;
    *value = (int)parsed;
    return true;
}

bool DocSoThuc(const wchar_t* text, double* value) {
    if (!text || !value || !*text) return false;
    wchar_t* end = NULL;
    double parsed = wcstod(text, &end);
    while (end && iswspace(*end)) ++end;
    if (end == text || (end && *end)) return false;
    *value = parsed;
    return true;
}

// Hai file du lieu nam cung thu muc voi file .exe
const wchar_t* TEN_FILE_SV = L"sinhvien.txt";
const wchar_t* TEN_FILE_DD = L"diemdanh.txt";
const wchar_t* TEN_FILE_BC = L"baocao.txt";

// Ba cau truc du lieu chinh nam trong setting.cpp
extern DanhSachDac danhSachDac;
extern DanhSachLienKet danhSachLienKet;
extern CayAVL cayXepHang;
extern LichSuDiemDanh lichSu;

// Tinh lai diem cho tat ca sinh vien (dinh nghia trong setting.cpp)
void TinhLaiDiemTatCa();

// Xoa du lieu cu trong bo nho truoc khi nap du lieu moi tu file
void XoaDuLieuCu() {
    KhoiTaoDanhSachDac(&danhSachDac);
    XoaToanBoLienKet(&danhSachLienKet);
    XoaToanBoCay(&cayXepHang);
    KhoiTaoLichSu(&lichSu);

    XoaBang(bangSinhVien);
    XoaBang(bangDiemDanh);
    XoaBang(bangXepHang);
}

// Nap lai bang sinh vien tren man hinh tu danh sach lien ket
void NapBangSinhVien() {
    XoaBang(bangSinhVien);

    for (NutLienKet* p = danhSachLienKet.dau; p != NULL; p = p->next) {
        ThemDong(bangSinhVien, p->sv.ma, p->sv.hoTen, p->sv.maLop, NULL);
    }
}

// Cac chuc nang doc/luu sinh vien se duoc bo sung khi tich hop.
void LuuFile() {
}

void DocFile() {
    // Cho tich hop doc file va nap sinh vien vao bang giao dien.
}

// ===== XUAT BAO CAO HOC VU =====
// Ghi ra baocao.txt: thong ke tong ket + bang xep hang day du
// Bang xep hang lay tu cay Order-Statistic Tree qua ham Select(k)
void XuatBaoCao() {
    if (danhSachDac.soLuong == 0) {
        CanhBao(L"Chưa có sinh viên nào để xuất báo cáo.");
        return;
    }

    FILE* f = NULL;
    _wfopen_s(&f, TEN_FILE_BC, L"w, ccs=UTF-8");
    if (f == NULL) {
        CanhBao(L"Không mở được file baocao.txt để ghi.");
        return;
    }

    // Lay ngay thang hien tai de ghi vao bao cao
    SYSTEMTIME t;
    GetLocalTime(&t);

    fwprintf(f, L"================================================================================\n");
    fwprintf(f, L"                 BAO CAO HOC VU - DA-030\n");
    fwprintf(f, L"                 DIEM DANH VA XEP HANG\n");
    fwprintf(f, L"Ngay xuat bao cao: %02d/%02d/%04d\n", t.wDay, t.wMonth, t.wYear);
    fwprintf(f, L"================================================================================\n\n");

    // ----- Phan 1: thong ke tong ket cua lop -----
    int tongBuoi = DemTongBuoiCuaLop(&lichSu);

    double tongDiem = 0;
    for (int i = 0; i < danhSachDac.soLuong; i++) {
        tongDiem += danhSachDac.ds[i].diem;
    }

    double diemTrungBinh = 0;
    if (danhSachDac.soLuong > 0) {
        diemTrungBinh = tongDiem / danhSachDac.soLuong;
    }

    fwprintf(f, L"------------------------------ THONG KE LOP -------------------------------\n");
    fwprintf(f, L"Tong so sinh vien       : %d\n", danhSachDac.soLuong);
    fwprintf(f, L"Tong so buoi hoc        : %d\n", tongBuoi);
    fwprintf(f, L"Diem trung binh lop     : %.2f\n", diemTrungBinh);
    fwprintf(f, L"================================================================================\n\n");

    // ----- Phan 2: bang xep hang day du -----
    // Duyet cay Order-Statistic Tree: Select(k) tra ve nguoi thu k
    // tu diem cao xuong thap, moi lan goi ton O(log n)
    fwprintf(f, L"------------------------------ BANG XEP HANG -------------------------------\n");
    fwprintf(f, L"Hang | Ma SV      | Ho va ten                 | Lop    | Giua ky | Cuoi ky | Chuyen can | Tong ket\n");
    fwprintf(f, L"-----+------------+---------------------------+--------+---------+---------+------------+----------\n");

    for (int hang = 1; hang <= cayXepHang.soLuong; hang++) {
        NutAVL* nut = Select(&cayXepHang, hang);
        if (nut == NULL) {
            break;
        }

        fwprintf(f, L"%4d | %-10s | %-25s | %-6s | %7.2f | %7.2f | %10.2f | %8.2f\n",
                 hang, nut->sv.ma, nut->sv.hoTen, nut->sv.maLop,
                 nut->sv.diemGiuaKy, nut->sv.diemCuoiKy,
                 nut->sv.diemChuyenCan, nut->sv.diem);
    }

    fwprintf(f, L"\n================================================================================\n");
    fwprintf(f, L"Cong thuc tong ket: giua ky * 30%% + cuoi ky * 50%% + chuyen can * 20%%\n");
    fwprintf(f, L"Ghi chu: Hang 1 la sinh vien co diem tong ket cao nhat.\n");

    fclose(f);

    ThongBao(L"Đã xuất báo cáo học vụ ra file baocao.txt.");
}
