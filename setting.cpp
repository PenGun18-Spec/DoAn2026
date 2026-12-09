// DA-030: cac chuc nang cua chuong trinh

#include "common.h"
#include "cautruc.h"
#include "CayAVL.h"
#include "SinhVien.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

// Ba cau truc du lieu cua chuong trinh
DanhSachDac danhSachDac;        // mang tinh
DanhSachLienKet danhSachLienKet; // danh sach lien ket
CayAVL cayXepHang;              // cay AVL + Order-Statistic Tree
CayAVL caySinhVien;
LichSuDiemDanh lichSu;          // lich su cac lan diem danh

// Dong bo ban ghi trong danh sach lien ket voi ban ghi chinh trong mang.
// fileio.cpp doc du lieu de ghi file tu danh sach lien ket, nen hai noi nay
// phai luon cung so buoi co mat, tong so buoi va diem.
void DongBoLienKet(const SinhVien* sv) {
    if (sv == NULL) return;

    NutAVL* nutAVL = timNutAVL(caySinhVien.goc, sv->ma);
    if (nutAVL != NULL) {
        nutAVL->sv = *sv;
    }

    NutLienKet* nut = TimLienKet(&danhSachLienKet, sv->ma);
    if (nut != NULL) {
        nut->sv = *sv;
    }
}

// Khoi tao ba cau truc, goi mot lan luc bat dau chuong trinh
void KhoiTaoDuLieu() {
    khoiTaoCayAVL(caySinhVien);
    KhoiTaoDanhSachDac(&danhSachDac);
    KhoiTaoDanhSachLienKet(&danhSachLienKet);
    KhoiTaoCay(&cayXepHang);
    KhoiTaoLichSu(&lichSu);
}

void ThemSinhVien() {
    wchar_t ma[MAX_CHU] = {};
    wchar_t ten[MAX_CHU] = {};
    wchar_t lop[MAX_CHU] = {};

    DocO(maSinhVien, ma);
    DocO(hoTen, ten);
    DocO(maLop, lop);

    if (ma[0] == L'\0' || ten[0] == L'\0' || lop[0] == L'\0') {
        CanhBao(L"Vui lòng nhập đầy đủ Mã SV, Họ tên và Mã lớp.");
        return;
    }

    if (timNutAVL(caySinhVien.goc, ma) != NULL) {
        CanhBao(L"Mã sinh viên này đã tồn tại.");
        return;
    }

    if (danhSachDac.soLuong >= MAX_SINH_VIEN) {
        CanhBao(L"Danh sách sinh viên đã đạt giới hạn hiện tại.");
        return;
    }

    SinhVien sv;
    khoiTaoSinhVien(sv, ma, ten, lop);

    if (!themSinhVienAVL(caySinhVien, sv)) {
        CanhBao(L"Mã sinh viên này đã tồn tại hoặc không hợp lệ.");
        return;
    }

    // Keep the attendance, grading and ranking structures synchronized.
    ThemDac(&danhSachDac, &sv);
    ThemLienKet(&danhSachLienKet, &sv);
    ThemCayTheoMa(&cayXepHang, &caySinhVien, &sv);
    ThemDong(bangSinhVien, sv.ma, sv.hoTen, sv.maLop, NULL);
    NapBangDiemSo();

    DatChuoi(maSinhVien, L"");
    DatChuoi(hoTen, L"");
    DatChuoi(maLop, L"");
    ChonO(maSinhVien);
    ThongBao(L"Đã thêm sinh viên.");
}

// Tinh lai diem cho tat ca sinh vien con lai
// Goi sau khi xoa sinh vien, vi tong so buoi cua lop co the giam
void TinhLaiDiemTatCa() {
    int tongBuoi = DemTongBuoiCuaLop(&lichSu);

    for (int i = 0; i < danhSachDac.soLuong; i++) {
        SinhVien* sv = &danhSachDac.ds[i];
        SinhVien svCu = *sv;

        sv->soBuoiCoMat = DemBuoiCoMatCuaSV(&lichSu, sv->ma);
        sv->tongSoBuoi = tongBuoi;

        sv->diemChuyenCan = tongBuoi > 0
            ? (double)sv->soBuoiCoMat / (double)tongBuoi * 10.0
            : 0;
        CapNhatDiemTongKet(sv);

        DongBoLienKet(sv);

        // Diem co the doi nen cap nhat lai trong cay xep hang
        // Neu sinh vien chua co trong cay (vua doc tu file) thi chen moi vao
        if (CapNhatCayTheoMa(&cayXepHang, &caySinhVien, &svCu, sv) == 0) {
            ThemCayTheoMa(&cayXepHang, &caySinhVien, sv);
        }
    }
}

void CapNhatDiemTongKet(SinhVien* sv) {
    if (sv == NULL) return;
    sv->diem = sv->diemGiuaKy * 0.30 + sv->diemCuoiKy * 0.50 +
               sv->diemChuyenCan * 0.20;
}

void NapBangDiemSo() {
    if (bangDiemSo == NULL) return;
    ListView_DeleteAllItems(bangDiemSo);

    for (int i = 0; i < danhSachDac.soLuong; i++) {
        const SinhVien* sv = &danhSachDac.ds[i];
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = i;
        item.pszText = const_cast<wchar_t*>(sv->ma);
        int dong = ListView_InsertItem(bangDiemSo, &item);

        wchar_t giuaKy[MAX_CHU], cuoiKy[MAX_CHU], chuyenCan[MAX_CHU], tongKet[MAX_CHU];
        swprintf_s(giuaKy, L"%.2f", sv->diemGiuaKy);
        swprintf_s(cuoiKy, L"%.2f", sv->diemCuoiKy);
        swprintf_s(chuyenCan, L"%.2f", sv->diemChuyenCan);
        swprintf_s(tongKet, L"%.2f", sv->diem);
        ListView_SetItemText(bangDiemSo, dong, 1, const_cast<wchar_t*>(sv->hoTen));
        ListView_SetItemText(bangDiemSo, dong, 2, giuaKy);
        ListView_SetItemText(bangDiemSo, dong, 3, cuoiKy);
        ListView_SetItemText(bangDiemSo, dong, 4, chuyenCan);
        ListView_SetItemText(bangDiemSo, dong, 5, tongKet);
    }
}

bool DocDiem(HWND o, double* diem) {
    wchar_t chuoi[64] = {};
    GetWindowTextW(o, chuoi, (int)_countof(chuoi));
    if (chuoi[0] == L'\0') return false;

    wchar_t* cuoi = NULL;
    double giaTri = wcstod(chuoi, &cuoi);
    while (cuoi && (*cuoi == L' ' || *cuoi == L'\t')) cuoi++;
    if (cuoi == chuoi || cuoi == NULL || *cuoi != L'\0' ||
        !(giaTri >= 0 && giaTri <= 10)) return false;
    *diem = giaTri;
    return true;
}

void CapNhatDiem() {
    wchar_t ma[MAX_CHU];
    double giuaKy, cuoiKy;
    DocO(maNhapDiem, ma);
    if (ma[0] == L'\0') {
        CanhBao(L"Vui lòng nhập mã sinh viên.");
        return;
    }
    if (!DocDiem(diemGiuaKy, &giuaKy) || !DocDiem(diemCuoiKy, &cuoiKy)) {
        CanhBao(L"Điểm giữa kỳ và cuối kỳ phải là số từ 0 đến 10.");
        return;
    }

    int viTri = TimDac(&danhSachDac, ma);
    if (viTri < 0) {
        CanhBao(L"Không tìm thấy sinh viên có mã này.");
        return;
    }

    SinhVien* sv = &danhSachDac.ds[viTri];
    SinhVien svCu = *sv;
    sv->diemGiuaKy = giuaKy;
    sv->diemCuoiKy = cuoiKy;
    CapNhatDiemTongKet(sv);
    DongBoLienKet(sv);
    if (CapNhatCayTheoMa(&cayXepHang, &caySinhVien, &svCu, sv) == 0) {
        ThemCayTheoMa(&cayXepHang, &caySinhVien, sv);
    }
    NapBangDiemSo();
    DatChuoi(maNhapDiem, L"");
    DatChuoi(diemGiuaKy, L"");
    DatChuoi(diemCuoiKy, L"");
    ChonO(maNhapDiem);
    ThongBao(L"Đã cập nhật điểm và điểm tổng kết.");
}

// Chuc nang se duoc bo sung khi tich hop AVL.
 void XoaSinhVien() {
        wchar_t ma[MAX_CHU];
        DocO(maSinhVien, ma);

        if (wcslen(ma) == 0) {
            CanhBao(L"Vui lòng nhập Mã SV cần xóa.");
            ChonO(maSinhVien);
            return;
        }

        NutAVL* nutSinhVien = timNutAVL(caySinhVien.goc, ma);
        if (nutSinhVien == nullptr) {
            CanhBao(L"Không tìm thấy sinh viên có mã này.");
            return;
        }
        SinhVien svXepHang = nutSinhVien->sv;
        if (!xoaSinhVienAVL(caySinhVien, ma)) return;

        XoaDac(&danhSachDac, ma);
        XoaLienKet(&danhSachLienKet, ma);
        XoaCayTheoSinhVien(&cayXepHang, &svXepHang);
        XoaBanGhiCuaSV(&lichSu, ma);
        TinhLaiDiemTatCa();
        NapBangDiemSo();

        // Xoa dong tuong ung tren bangSinhVien (neu ListView)
        if (bangSinhVien != NULL) {
            int tongDong = ListView_GetItemCount(bangSinhVien);
            for (int i = 0; i < tongDong; i++) {
                wchar_t maDong[MAX_CHU] = {};
                ListView_GetItemText(bangSinhVien, i, 0, maDong, MAX_CHU);
                if (wcscmp(maDong, ma) == 0) {
                    ListView_DeleteItem(bangSinhVien, i);
                    break;
                }
            }
        }

        DatChuoi(maSinhVien, L"");
        ChonO(maSinhVien);
        ThongBao(L"Đã xóa sinh viên.");
    }

// Chuc nang se duoc bo sung khi tich hop AVL.
 void SuaSinhVien() {
     wchar_t maCu[MAX_CHU] = {};
     wchar_t maMoi[MAX_CHU] = {};
     wchar_t tenMoi[MAX_CHU] = {};
     wchar_t lopMoi[MAX_CHU] = {};

     DocO(maSinhVien, maMoi);
     DocO(hoTen, tenMoi);
     DocO(maLop, lopMoi);

     int dongChon = (bangSinhVien != NULL) ? ListView_GetNextItem(bangSinhVien, -1, LVNI_SELECTED) : -1;
     if (dongChon != -1) {
         ListView_GetItemText(bangSinhVien, dongChon, 0, maCu, MAX_CHU);
         // Neu chon dong tren bang nhung bo trong o Ma SV -> giu nguyen ma cu
         if (wcslen(maMoi) == 0) {
             wcsncpy_s(maMoi, MAX_CHU, maCu, _TRUNCATE);
         }
     }
     else {
         wcsncpy_s(maCu, MAX_CHU, maMoi, _TRUNCATE);
     }

     if (wcslen(maCu) == 0 || wcslen(maMoi) == 0 || wcslen(tenMoi) == 0 || wcslen(lopMoi) == 0) {
         CanhBao(L"Nhập đầy đủ Mã SV, Họ tên, Mã lớp.");
         return;
     }

      if (timNutAVL(caySinhVien.goc, maCu) == nullptr) {
          CanhBao(L"Không tìm thấy sinh viên cần sửa trên cây AVL.");
          return;
      }

      int viTriSinhVien = TimDac(&danhSachDac, maCu);
      if (viTriSinhVien < 0) {
          CanhBao(L"Không tìm thấy hồ sơ sinh viên trong danh sách.");
          return;
      }
      SinhVien svCu = danhSachDac.ds[viTriSinhVien];

     if (wcscmp(maCu, maMoi) != 0 && timNutAVL(caySinhVien.goc, maMoi) != nullptr) {
         CanhBao(L"Mã sinh viên mới đã tồn tại, không thể sửa trùng.");
         return;
     }

      if (!suaSinhVienAVL(caySinhVien, maCu, maMoi, tenMoi, lopMoi)) {
          CanhBao(L"Cập nhật thông tin sinh viên thất bại.");
          return;
      }

       NutAVL* nutMoi = timNutAVL(caySinhVien.goc, maMoi);
       if (nutMoi != nullptr) {
           // Keep the current grades and attendance; the ID AVL stores a separate copy.
           SinhVien svMoi = danhSachDac.ds[viTriSinhVien];
           wcsncpy_s(svMoi.ma, MAX_CHU, maMoi, _TRUNCATE);
           wcsncpy_s(svMoi.hoTen, MAX_CHU, tenMoi, _TRUNCATE);
           wcsncpy_s(svMoi.maLop, MAX_CHU, lopMoi, _TRUNCATE);
           danhSachDac.ds[viTriSinhVien] = svMoi;
           nutMoi->sv = svMoi;
           XoaLienKet(&danhSachLienKet, maCu);
           ThemLienKet(&danhSachLienKet, &svMoi);
           if (CapNhatCayTheoMa(&cayXepHang, &caySinhVien, &svCu, &svMoi) == 0) {
               ThemCayTheoMa(&cayXepHang, &caySinhVien, &svMoi);
           }
           for (int i = 0; i < lichSu.soLuong; ++i) {
              if (wcscmp(lichSu.ds[i].ma, maCu) == 0) {
                  wcsncpy_s(lichSu.ds[i].ma, MAX_CHU, maMoi, _TRUNCATE);
              }
          }
           TinhLaiDiemTatCa();
           NapBangDiemSo();
       }

     if (bangSinhVien != NULL) {
         int viTriDong = dongChon;
         if (viTriDong == -1) {
             int tongDong = ListView_GetItemCount(bangSinhVien);
             for (int i = 0; i < tongDong; i++) {
                 wchar_t maDong[MAX_CHU] = {};
                 ListView_GetItemText(bangSinhVien, i, 0, maDong, MAX_CHU);
                 if (wcscmp(maDong, maCu) == 0) {
                     viTriDong = i;
                     break;
                 }
             }
         }

         if (viTriDong != -1) {
             ListView_SetItemText(bangSinhVien, viTriDong, 0, maMoi);
             ListView_SetItemText(bangSinhVien, viTriDong, 1, tenMoi);
             ListView_SetItemText(bangSinhVien, viTriDong, 2, lopMoi);
         }
     }

     DatChuoi(maSinhVien, L"");
     DatChuoi(hoTen, L"");
     DatChuoi(maLop, L"");
     ChonO(maSinhVien);

     ThongBao(L"Đã cập nhật sinh viên.");
 }

// Luu mot lan diem danh
void LuuDiemDanh() {
    wchar_t ma[MAX_CHU];
    DocO(maDiemDanh, ma);

    // Kiem tra da nhap ma sinh vien chua
    if (wcslen(ma) == 0) {
        CanhBao(L"Vui lòng nhập Mã SV cần điểm danh.");
        return;
    }

    // Tim sinh vien trong danh sach
    int viTri = TimDac(&danhSachDac, ma);
    if (viTri == -1) {
        CanhBao(L"Không tìm thấy sinh viên có mã này.");
        return;
    }

    // Lay ngay hoc va trang thai co mat
    SYSTEMTIME ngay = LayNgay(ngayHoc);
    bool coMatHomNay = DangChon(coMat);

    // Chan diem danh trung: mot sinh vien chi duoc diem danh mot lan trong mot ngay
    if (DaDiemDanh(&lichSu, ma, ngay.wDay, ngay.wMonth, ngay.wYear) == 1) {
        CanhBao(L"Sinh viên này đã được điểm danh trong ngày này.");
        return;
    }

    // Luu ban ghi vao lich su
    int coMatSo = 0;
    if (coMatHomNay) {
        coMatSo = 1;
    }

    if (ThemBanGhi(&lichSu, ma, ngay.wDay, ngay.wMonth, ngay.wYear, coMatSo) == 0) {
        CanhBao(L"Lịch sử điểm danh đã đầy.");
        return;
    }

    // Cap nhat so buoi cua tat ca sinh vien va tinh lai diem.
    // Ham nay cung dong bo danh sach lien ket, la noi LuuFile() se doc.
    TinhLaiDiemTatCa();

    // Lay lai ban ghi sau khi dong bo de cap nhat dung thong tin tren bang.
    SinhVien* sv = &danhSachDac.ds[viTri];

    // Hien ket qua len bang diem danh
    wchar_t ngayChu[MAX_CHU];
    swprintf_s(ngayChu, L"%02d/%02d/%04d", ngay.wDay, ngay.wMonth, ngay.wYear);

    wchar_t trangThai[MAX_CHU];
    if (coMatHomNay) {
        wcscpy_s(trangThai, L"Có mặt");
    } else {
        wcscpy_s(trangThai, L"Vắng");
    }

    ThemDong(bangDiemDanh, sv->ma, ngayChu, trangThai, NULL);

    // Xoa o nhap va dua con tro ve
    DatChuoi(maDiemDanh, L"");
    ChonO(maDiemDanh);

    ThongBao(L"Đã lưu điểm danh.");
}

// Xem bang xep hang Top K
void XemXepHang() {
    // Doc so K
    int k = LaySo(topKEdit);
    if (k < 1) {
        CanhBao(L"Số K phải lớn hơn 0.");
        return;
    }

    if (cayXepHang.soLuong == 0) {
        CanhBao(L"Chưa có sinh viên nào trong danh sách.");
        return;
    }

    // Neu K lon hon so sinh vien thi chi lay het danh sach
    if (k > cayXepHang.soLuong) {
        k = cayXepHang.soLuong;
    }

    // Xoa bang cu truoc khi dien ket qua moi
    XoaBang(bangXepHang);

    // Dung Select(k) cua Order-Statistic Tree de lay tung nguoi
    // Khong can sap xep lai danh sach, moi lan lay chi ton O(log n)
    for (int hang = 1; hang <= k; hang++) {
        NutAVL* nut = Select(&cayXepHang, hang);
        if (nut == NULL) {
            break;
        }

        // Cay AVL duoc sap xep theo diem tong ket.
        wchar_t hangChu[MAX_CHU];
        swprintf_s(hangChu, L"%d", hang);

        wchar_t chuyenCan[MAX_CHU], giuaKy[MAX_CHU], cuoiKy[MAX_CHU], tongKet[MAX_CHU];
        swprintf_s(chuyenCan, L"%.2f", nut->sv.diemChuyenCan);
        swprintf_s(giuaKy, L"%.2f", nut->sv.diemGiuaKy);
        swprintf_s(cuoiKy, L"%.2f", nut->sv.diemCuoiKy);
        swprintf_s(tongKet, L"%.2f", nut->sv.diem);

        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = ListView_GetItemCount(bangXepHang);
        item.pszText = hangChu;
        int dong = ListView_InsertItem(bangXepHang, &item);
        ListView_SetItemText(bangXepHang, dong, 1, const_cast<wchar_t*>(nut->sv.ma));
        ListView_SetItemText(bangXepHang, dong, 2, const_cast<wchar_t*>(nut->sv.hoTen));
        ListView_SetItemText(bangXepHang, dong, 3, chuyenCan);
        ListView_SetItemText(bangXepHang, dong, 4, giuaKy);
        ListView_SetItemText(bangXepHang, dong, 5, cuoiKy);
        ListView_SetItemText(bangXepHang, dong, 6, tongKet);
    }

    // Bao ket qua
    wchar_t thongBao[MAX_CHU];
    swprintf_s(thongBao, L"Đã hiển thị Top %d sinh viên.", k);
    ThongBao(thongBao);
}

void TraCuuHangSinhVien() {
    wchar_t ma[MAX_CHU] = {};
    DocO(maTraCuuHang, ma);
    if (ma[0] == L'\0') {
        CanhBao(L"Nhập mã sinh viên cần tra hạng.");
        return;
    }

    NutAVL* nutSinhVien = timNutAVL(caySinhVien.goc, ma);
    if (nutSinhVien == nullptr) {
        CanhBao(L"Không tìm thấy sinh viên có mã này.");
        return;
    }

    int hang = Rank(&cayXepHang, &nutSinhVien->sv);
    if (hang == 0) {
        CanhBao(L"Chưa có thứ hạng cho sinh viên này.");
        return;
    }

    wchar_t thongBao[256];
    swprintf_s(thongBao, L"Sinh viên %ls đứng hạng %d.", ma, hang);
    ThongBao(thongBao);
}
