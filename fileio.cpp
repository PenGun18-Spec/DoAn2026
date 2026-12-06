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

// ===== LUU FILE =====
// sinhvien.txt : ma|hoTen|maLop|soBuoiCoMat|tongSoBuoi|diemGiuaKy|diemCuoiKy
// diemdanh.txt : ma|ngay|thang|nam|coMat
void LuuFile() {
    FILE* f = NULL;

    // --- Ghi danh sach sinh vien ---
    _wfopen_s(&f, TEN_FILE_SV, L"w, ccs=UTF-8");
    if (f == NULL) {
        CanhBao(L"Không mở được file sinhvien.txt để ghi.");
        return;
    }

    fwprintf(f, L"# DA-030 - Danh sach sinh vien\n");
    fwprintf(f, L"# ma|hoTen|maLop|soBuoiCoMat|tongSoBuoi|diemGiuaKy|diemCuoiKy\n");

    for (NutLienKet* p = danhSachLienKet.dau; p != NULL; p = p->next) {
        fwprintf(f, L"%s|%s|%s|%d|%d|%.2f|%.2f\n",
                 p->sv.ma, p->sv.hoTen, p->sv.maLop,
                 p->sv.soBuoiCoMat, p->sv.tongSoBuoi,
                 p->sv.diemGiuaKy, p->sv.diemCuoiKy);
    }
    fclose(f);

    // --- Ghi lich su diem danh ---
    _wfopen_s(&f, TEN_FILE_DD, L"w, ccs=UTF-8");
    if (f == NULL) {
        CanhBao(L"Không mở được file diemdanh.txt để ghi.");
        return;
    }

    fwprintf(f, L"# DA-030 - Lich su diem danh\n");
    fwprintf(f, L"# ma|ngay|thang|nam|coMat\n");
    for (int i = 0; i < lichSu.soLuong; i++) {
        fwprintf(f, L"%s|%d|%d|%d|%d\n",
                 lichSu.ds[i].ma,
                 lichSu.ds[i].ngay, lichSu.ds[i].thang, lichSu.ds[i].nam,
                 lichSu.ds[i].coMat);
    }
    fclose(f);

    ThongBao(L"Đã lưu dữ liệu vào file.");
}

// ===== DOC FILE =====
void DocFile() {
    FILE* f = NULL;

    // --- Doc danh sach sinh vien ---
    _wfopen_s(&f, TEN_FILE_SV, L"r, ccs=UTF-8");
    if (f == NULL) {
        CanhBao(L"Không tìm thấy file sinhvien.txt.");
        return;
    }

    // Xoa het du lieu cu trong bo nho roi nap lai tu dau
    XoaDuLieuCu();

    wchar_t ma[MAX_CHU];
    wchar_t ten[MAX_CHU];
    wchar_t lop[MAX_CHU];
    int soBuoiCoMat;
    int tongSoBuoi;
    double diemGiuaKy;
    double diemCuoiKy;

    // Chia truong truoc khi parse de chap nhan khoang trang quanh dau |.
    wchar_t dong[512];
    while (fgetws(dong, (int)_countof(dong), f) != NULL) {
        CatKhoangTrang(dong);
        if (dong[0] == L'\0' || dong[0] == L'=' || dong[0] == L'-' || dong[0] == L'#' ||
            wcsncmp(dong, L"DANH SACH", 9) == 0 ||
            wcsncmp(dong, L"Ma SV", 5) == 0 ||
            wcsncmp(dong, L"Ghi chu:", 8) == 0) {
            continue;
        }

        wchar_t* truong[7] = {};
        int soTruong = TachTruong(dong, truong, (int)_countof(truong));
        if ((soTruong != 5 && soTruong != 7) ||
            wcslen(truong[0]) >= _countof(ma) ||
            wcslen(truong[1]) >= _countof(ten) ||
            wcslen(truong[2]) >= _countof(lop) ||
            !DocSoNguyen(truong[3], &soBuoiCoMat) ||
            !DocSoNguyen(truong[4], &tongSoBuoi)) {
            continue;
        }
        if (soTruong == 7) {
            if (!DocSoThuc(truong[5], &diemGiuaKy) ||
                !DocSoThuc(truong[6], &diemCuoiKy)) continue;
        } else {
            diemGiuaKy = 0;
            diemCuoiKy = 0;
        }

        SinhVien sv;
        wcscpy_s(sv.ma, truong[0]);
        wcscpy_s(sv.hoTen, truong[1]);
        wcscpy_s(sv.maLop, truong[2]);
        sv.soBuoiCoMat = soBuoiCoMat;
        sv.tongSoBuoi = tongSoBuoi;
        sv.diemGiuaKy = diemGiuaKy;
        sv.diemCuoiKy = diemCuoiKy;
        sv.diemChuyenCan = 0;
        sv.diem = 0;

        ThemDac(&danhSachDac, &sv);
        ThemLienKet(&danhSachLienKet, &sv);
    }
    fclose(f);

    // --- Doc lich su diem danh ---
    _wfopen_s(&f, TEN_FILE_DD, L"r, ccs=UTF-8");

    if (f != NULL) {
        int ngay, thang, nam, coMat;
        wchar_t dongDD[512];

        // Ho tro ca du lieu dang ma|ngay|thang|nam|coMat va bang cu.
        while (fgetws(dongDD, (int)_countof(dongDD), f) != NULL) {
            CatKhoangTrang(dongDD);
            if (dongDD[0] == L'\0' || dongDD[0] == L'=' || dongDD[0] == L'-' || dongDD[0] == L'#' ||
                wcsncmp(dongDD, L"LICH SU", 7) == 0 ||
                wcsncmp(dongDD, L"Ma SV", 5) == 0 ||
                wcsncmp(dongDD, L"Ghi chu:", 8) == 0) {
                continue;
            }

            wchar_t* truong[5] = {};
            int soTruong = TachTruong(dongDD, truong, (int)_countof(truong));
            if (soTruong == 5) {
                if (wcslen(truong[0]) >= MAX_CHU ||
                    !DocSoNguyen(truong[1], &ngay) ||
                    !DocSoNguyen(truong[2], &thang) ||
                    !DocSoNguyen(truong[3], &nam) ||
                    !DocSoNguyen(truong[4], &coMat)) continue;
                if (ngay < 1 || ngay > 31 || thang < 1 || thang > 12 ||
                    nam < 1 || (coMat != 0 && coMat != 1)) continue;
                ThemBanGhi(&lichSu, truong[0], ngay, thang, nam, coMat);
                continue;
            }

            if (soTruong != 3 || wcslen(truong[0]) >= MAX_CHU) continue;
            if (swscanf_s(truong[1], L"%d/%d/%d", &ngay, &thang, &nam) != 3 ||
                ngay < 1 || ngay > 31 || thang < 1 || thang > 12 || nam < 1) continue;

            const wchar_t* status = truong[2];
            if (_wcsicmp(status, L"Co mat") == 0 || _wcsicmp(status, L"Có mặt") == 0) {
                coMat = 1;
            } else if (_wcsicmp(status, L"Vang") == 0 || _wcsicmp(status, L"Vắng") == 0) {
                coMat = 0;
            } else {
                continue;
            }
            ThemBanGhi(&lichSu, truong[0], ngay, thang, nam, coMat);
        }
        fclose(f);
    }

    if (lichSu.soLuong > 0) {
        // Co lich su diem danh thi tinh lai diem tu lich su
        TinhLaiDiemTatCa();
    } else {
        // Khong co lich su thi dung so buoi da luu san trong file sinh vien
        for (int i = 0; i < danhSachDac.soLuong; i++) {
            SinhVien* sv = &danhSachDac.ds[i];

            sv->diemChuyenCan = sv->tongSoBuoi > 0
                ? (double)sv->soBuoiCoMat / (double)sv->tongSoBuoi * 10.0
                : 0;
            CapNhatDiemTongKet(sv);
            DongBoLienKet(sv);

            ThemCay(&cayXepHang, sv);
        }
    }

    // Nap lai bang sinh vien tren man hinh
    NapBangSinhVien();
    NapBangDiemSo();

    // Nap lai bang diem danh tren man hinh
    for (int i = 0; i < lichSu.soLuong; i++) {
        wchar_t ngayChu[MAX_CHU];
        swprintf_s(ngayChu, L"%02d/%02d/%04d",
                   lichSu.ds[i].ngay, lichSu.ds[i].thang, lichSu.ds[i].nam);

        wchar_t trangThai[MAX_CHU];
        if (lichSu.ds[i].coMat == 1) {
            wcscpy_s(trangThai, L"Có mặt");
        } else {
            wcscpy_s(trangThai, L"Vắng");
        }

        ThemDong(bangDiemDanh, lichSu.ds[i].ma, ngayChu, trangThai, NULL);
    }

    ThongBao(L"Đã đọc dữ liệu từ file.");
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
