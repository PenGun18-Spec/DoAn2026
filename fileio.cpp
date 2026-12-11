// DA-030: luu va doc du lieu tu file
// Dung file text phan cach bang dau | cho de mo bang Notepad

#include "common.h"
#include "cautruc.h"
#include "fileio.h"
#include "CayAVL.h"
extern LichSuDiemDanh lichSu;

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>
#include <float.h>
// Nap lich su diem danh len bang giao dien
void NapBangDiemDanh() {
    if (bangDiemDanh == NULL) return;

    for (int i = 0; i < lichSu.soLuong; i++) {
        BanGhiDiemDanh* bd = &lichSu.ds[i];

        wchar_t ngayChu[MAX_CHU];

        swprintf_s(
            ngayChu,
            MAX_CHU,
            L"%02d/%02d/%04d",
            bd->ngay,
            bd->thang,
            bd->nam
        );

        const wchar_t* trangThai =
            bd->coMat ? L"Có mặt" : L"Vắng";

        ThemDong(
            bangDiemDanh,
            bd->ma,
            ngayChu,
            trangThai,
            NULL
        );
    }
}
void NapBangDiemSo();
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
    wchar_t* doc = dong;
    wchar_t* ghi = dong;
    truong[soTruong++] = ghi;
    while (*doc) {
        if (*doc == L'\\' && doc[1] != L'\0') {
            ++doc;
            *ghi++ = *doc++;
        } else if (*doc == L'|') {
            ++doc;
            *ghi++ = L'\0';
            if (soTruong == sucChua) return 0;
            truong[soTruong++] = ghi;
        } else {
            *ghi++ = *doc++;
        }
    }
    *ghi = L'\0';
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
extern CayAVL caySinhVien;
extern LichSuDiemDanh lichSu;

// Tinh lai diem cho tat ca sinh vien (dinh nghia trong setting.cpp)
void TinhLaiDiemTatCa();

// Xoa du lieu cu trong bo nho truoc khi nap du lieu moi tu file
void XoaDuLieuCu() {
    giaiPhongCayAVL(caySinhVien);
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

static bool GhiTruong(FILE* f, const wchar_t* value) {
    for (const wchar_t* p = value; *p; ++p) {
        if ((*p == L'|' || *p == L'\\') && fputwc(L'\\', f) == WEOF) return false;
        if (fputwc(*p, f) == WEOF) return false;
    }
    return true;
}

static bool DocSinhVien(FILE* f, DanhSachDac* ds) {
    wchar_t dong[1024];
    while (fgetws(dong, _countof(dong), f)) {
        wchar_t* truong[9];
        if (TachTruong(dong, truong, _countof(truong)) != 9 ||
            ds->soLuong >= MAX_SINH_VIEN ||
            wcslen(truong[0]) == 0 || wcslen(truong[0]) >= MAX_CHU ||
            wcslen(truong[1]) == 0 || wcslen(truong[1]) >= MAX_CHU ||
            wcslen(truong[2]) == 0 || wcslen(truong[2]) >= MAX_CHU) return false;

        SinhVien sv = {};
        wcsncpy_s(sv.ma, MAX_CHU, truong[0], _TRUNCATE);
        wcsncpy_s(sv.hoTen, MAX_CHU, truong[1], _TRUNCATE);
        wcsncpy_s(sv.maLop, MAX_CHU, truong[2], _TRUNCATE);
        if (!DocSoNguyen(truong[3], &sv.soBuoiCoMat) ||
            !DocSoNguyen(truong[4], &sv.tongSoBuoi) ||
            !DocSoThuc(truong[5], &sv.diemGiuaKy) ||
            !DocSoThuc(truong[6], &sv.diemCuoiKy) ||
            !DocSoThuc(truong[7], &sv.diemChuyenCan) ||
            !DocSoThuc(truong[8], &sv.diem) ||
            sv.soBuoiCoMat > sv.tongSoBuoi || sv.diemGiuaKy < 0.0 || sv.diemGiuaKy > 10.0 ||
            sv.diemCuoiKy < 0.0 || sv.diemCuoiKy > 10.0 ||
            sv.diemChuyenCan < 0.0 || sv.diemChuyenCan > 10.0 || sv.diem < 0.0 ||
            sv.diem > 10.0 || _finite(sv.diemGiuaKy) == 0 || _finite(sv.diemCuoiKy) == 0 ||
            _finite(sv.diemChuyenCan) == 0 || _finite(sv.diem) == 0) return false;
        if (TimDac(ds, sv.ma) >= 0) return false;
        ds->ds[ds->soLuong++] = sv;
    }
    return feof(f) != 0 && ferror(f) == 0;
}

static bool DocDiemDanh(FILE* f, const DanhSachDac* sinhVien, LichSuDiemDanh* lichSuMoi) {
    wchar_t dong[1024];
    while (fgetws(dong, _countof(dong), f)) {
        wchar_t* truong[5];
        int ngay, thang, nam, coMat;
        if (TachTruong(dong, truong, _countof(truong)) != 5 ||
            lichSuMoi->soLuong >= MAX_DIEM_DANH ||
            TimDac(const_cast<DanhSachDac*>(sinhVien), truong[0]) < 0 ||
            !DocSoNguyen(truong[1], &ngay) || !DocSoNguyen(truong[2], &thang) ||
            !DocSoNguyen(truong[3], &nam) || !DocSoNguyen(truong[4], &coMat) ||
            ngay < 1 || ngay > 31 || thang < 1 || thang > 12 || nam < 1 || coMat > 1 ||
            DaDiemDanh(lichSuMoi, truong[0], ngay, thang, nam)) return false;
        if (!ThemBanGhi(lichSuMoi, truong[0], ngay, thang, nam, coMat)) return false;
    }
    return feof(f) != 0 && ferror(f) == 0;
}

static void HuyFileTam(FILE*& f, const wchar_t* path) {
    if (f) fclose(f);
    _wremove(path);
}


void LuuFile() {
    const wchar_t* fileSvTam = L"sinhvien.txt.tmp";
    const wchar_t* fileDdTam = L"diemdanh.txt.tmp";

    FILE* fSv = NULL;
    FILE* fDd = NULL;

    if (_wfopen_s(&fSv, fileSvTam, L"w, ccs=UTF-8") != 0 ||
        _wfopen_s(&fDd, fileDdTam, L"w, ccs=UTF-8") != 0) {

        HuyFileTam(fSv, fileSvTam);
        HuyFileTam(fDd, fileDdTam);

        CanhBao(L"Không mở được file tạm để lưu dữ liệu.");
        return;
    }

    bool thanhCong = true;

    // 1. Luu danh sach sinh vien
    for (int i = 0; i < danhSachDac.soLuong && thanhCong; i++) {
        SinhVien* sv = &danhSachDac.ds[i];

        thanhCong =
            GhiTruong(fSv, sv->ma) &&
            fputwc(L'|', fSv) != WEOF &&
            GhiTruong(fSv, sv->hoTen) &&
            fputwc(L'|', fSv) != WEOF &&
            GhiTruong(fSv, sv->maLop) &&
            fwprintf(fSv, L"|%d|%d|%.17g|%.17g|%.17g|%.17g\n",
                sv->soBuoiCoMat,
                sv->tongSoBuoi,
                sv->diemGiuaKy,
                sv->diemCuoiKy,
                sv->diemChuyenCan,
                sv->diem) >= 0;
    }

    // 2. Luu lich su diem danh
    for (int i = 0; i < lichSu.soLuong && thanhCong; i++) {
        BanGhiDiemDanh* bd = &lichSu.ds[i];

        thanhCong =
            GhiTruong(fDd, bd->ma) &&
            fwprintf(fDd, L"|%d|%d|%d|%d\n",
                bd->ngay,
                bd->thang,
                bd->nam,
                bd->coMat) >= 0;
    }

    // 3. Kiem tra loi ghi file
    if (fflush(fSv) != 0 || ferror(fSv) ||
        fflush(fDd) != 0 || ferror(fDd)) {
        thanhCong = false;
    }

    if (fclose(fSv) != 0) thanhCong = false;
    fSv = NULL;

    if (fclose(fDd) != 0) thanhCong = false;
    fDd = NULL;

    if (!thanhCong) {
        _wremove(fileSvTam);
        _wremove(fileDdTam);
        CanhBao(L"Lỗi khi ghi dữ liệu vào file.");
        return;
    }

    // 4. Thay file sinh vien cu
    if (!MoveFileExW(
        fileSvTam,
        TEN_FILE_SV,
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {

        _wremove(fileSvTam);
        _wremove(fileDdTam);

        CanhBao(L"Không thể cập nhật file sinhvien.txt.");
        return;
    }

    // 5. Thay file diem danh cu
    if (!MoveFileExW(
        fileDdTam,
        TEN_FILE_DD,
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {

        _wremove(fileDdTam);
        CanhBao(L"Không thể cập nhật file diemdanh.txt.");
        return;
    }

    ThongBao(L"Đã lưu dữ liệu thành công.");
}



void DocFile() {
    FILE* fSv = NULL;
    FILE* fDd = NULL;

    // Tao danh sach tam de doc du lieu
    DanhSachDac dsMoi = {};
    LichSuDiemDanh lichSuMoi = {};

    // 1. Mo file sinh vien
    if (_wfopen_s(&fSv, TEN_FILE_SV, L"r, ccs=UTF-8") != 0) {
        CanhBao(L"Không mở được file sinhvien.txt.");
        return;
    }

    // 2. Mo file diem danh
    if (_wfopen_s(&fDd, TEN_FILE_DD, L"r, ccs=UTF-8") != 0) {
        fclose(fSv);
        CanhBao(L"Không mở được file diemdanh.txt.");
        return;
    }

    // 3. Doc danh sach sinh vien
    bool thanhCong = DocSinhVien(fSv, &dsMoi);

    // 4. Neu doc sinh vien thanh cong thi doc diem danh
    if (thanhCong) {
        thanhCong = DocDiemDanh(fDd, &dsMoi, &lichSuMoi);
    }

    // 5. Dong file
    if (fSv != NULL) {
        fclose(fSv);
        fSv = NULL;
    }

    if (fDd != NULL) {
        fclose(fDd);
        fDd = NULL;
    }
    // 6. Kiem tra ket qua
    if (!thanhCong) {
        CanhBao(L"Dữ liệu trong file không hợp lệ hoặc bị lỗi.");
        return;
    }

    // 7. Xoa du lieu cu trong bo nho
    XoaDuLieuCu();

    // 8. Nap du lieu moi vao danh sach chinh
    danhSachDac = dsMoi;
    lichSu = lichSuMoi;

    // 9. Nap sinh vien vao danh sach lien ket va cay AVL
    for (int i = 0; i < danhSachDac.soLuong; i++) {
        SinhVien* sv = &danhSachDac.ds[i];

        ThemLienKet(&danhSachLienKet, sv);

        themSinhVienAVL(caySinhVien, *sv);
    }

    // 10. Tinh lai diem va cap nhat bang
    TinhLaiDiemTatCa();

    NapBangSinhVien();
    NapBangDiemSo();
    NapBangDiemDanh();

    ThongBao(L"Đọc dữ liệu từ file thành công.");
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
