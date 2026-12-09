// DA-030: giao dien

#include "functions.h"
#include "CayAVL.h"
extern CayAVL caySinhVien;
// ===== Cac cua so con =====
HWND cuaSo = NULL;
HWND tab = NULL;
HWND nutDangXuat = NULL;
HWND trang[5] = {NULL, NULL, NULL, NULL, NULL};

HWND maSinhVien = NULL, hoTen = NULL, maLop = NULL, bangSinhVien = NULL;
HWND maDiemDanh = NULL, ngayHoc = NULL, coMat = NULL, bangDiemDanh = NULL;
HWND topKEdit = NULL, bangXepHang = NULL, maTraCuuHang = NULL;
HWND maNhapDiem = NULL, diemGiuaKy = NULL, diemCuoiKy = NULL, bangDiemSo = NULL;
HFONT gFontTieuDeTrang = NULL;
HWND tenTaiKhoanMoi = NULL, matKhauMoi = NULL, xacNhanMatKhauMoi = NULL;
HWND loaiTaiKhoanMoi = NULL;
bool gNguoiDungLaQuanTri = false;
bool gNguoiDungLaSinhVien = false;
bool gYeuCauDangXuat = false;

void TaoTieuDeTrang(HWND p, const wchar_t* tieuDe, const wchar_t* moTa) {
    HWND tieuDeControl = TaoNhan(p, tieuDe, 22, 16, 600);
    HWND moTaControl = TaoNhan(p, moTa, 22, 44, 700);
    SendMessageW(tieuDeControl, WM_SETFONT, (WPARAM)gFontTieuDeTrang, TRUE);
}

// ===== Tao giao dien tung trang =====

// Trang Sinh vien: ba o nhap, nam nut Them/Xoa/Sua/Luu file/Doc file, bang
void TaoTrangSinhVien(HWND p) {
    TaoTieuDeTrang(p, L"QUẢN LÝ SINH VIÊN", L"Thêm, cập nhật hồ sơ và quản lý danh sách lớp học.");
    TaoNhan(p, L"Mã SV", 22, 88, 60);
    maSinhVien = TaoO(p, IDC_MA_SV, 88, 84, 145);

    TaoNhan(p, L"Họ tên", 255, 88, 60);
    hoTen = TaoO(p, IDC_HO_TEN, 319, 84, 220);

    TaoNhan(p, L"Mã lớp", 560, 88, 58);
    maLop = TaoO(p, IDC_MA_LOP, 622, 84, 130);

    TaoNut(p, IDC_BTN_THEM_SV, L"Thêm sinh viên", 22, 126, 132);
    TaoNut(p, IDC_BTN_XOA_SV, L"Xóa", 164, 126, 90);
    TaoNut(p, IDC_BTN_SUA_SV, L"Sửa", 264, 126, 90);

    TaoNut(p, IDC_BTN_LUU_FILE, L"Lưu dữ liệu", 380, 126, 112);
    TaoNut(p, IDC_BTN_DOC_FILE, L"Đọc dữ liệu", 502, 126, 112);
    TaoNut(p, IDC_BTN_XUAT_BAO_CAO, L"Xuất báo cáo", 624, 126, 126);

    bangSinhVien = TaoBang(p, IDC_BANG_SINH_VIEN,
                           L"Mã sinh viên", L"Họ tên", L"Mã lớp", NULL, NULL, NULL, NULL, 176);
}

// Trang Diem danh: o ma SV, chon ngay, check Co mat, nut Luu, bang
void TaoTrangDiemDanh(HWND p) {
    TaoTieuDeTrang(p, L"ĐIỂM DANH", L"Ghi nhận chuyên cần theo ngày và theo dõi trạng thái từng sinh viên.");
    TaoNhan(p, L"Mã SV", 22, 88, 60);
    maDiemDanh = TaoO(p, IDC_MA_DIEM_DANH, 88, 84, 160);

    TaoNhan(p, L"Ngày học", 270, 88, 85);
    ngayHoc = CreateWindowExW(0, DATETIMEPICK_CLASSW, L"",
                              WS_CHILD | WS_VISIBLE | WS_TABSTOP | DTS_SHORTDATEFORMAT,
                               360, 84, 170, 28, p,
                              (HMENU)(INT_PTR)IDC_NGAY_HOC, hInst, NULL);
    DatFont(ngayHoc);

    coMat = CreateWindowExW(0, L"BUTTON", L"Có mặt",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                              552, 86, 120, 28, p,
                            (HMENU)(INT_PTR)IDC_CO_MAT, hInst, NULL);
    DatFont(coMat);
    SendMessageW(coMat, BM_SETCHECK, BST_CHECKED, 0);

    TaoNut(p, IDC_BTN_LUU_DIEM_DANH, L"Ghi nhận điểm danh", 684, 82, 164);

    bangDiemDanh = TaoBang(p, IDC_BANG_DIEM_DANH,
                           L"Mã sinh viên", L"Ngày học", L"Trạng thái", NULL, NULL, NULL, NULL, 140);
}

// Trang Xep hang: o nhap K, nut tang giam, nut Xem, bang
void TaoTrangXepHang(HWND p) {
    TaoTieuDeTrang(p, L"XẾP HẠNG HỌC TẬP",
                   L"Xem Top K hoặc tra hạng theo mã; đồng điểm xếp theo mã sinh viên tăng dần.");
    TaoNhan(p, L"Số lượng sinh viên (K)", 22, 88, 190);

    topKEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"1",
                               WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER | ES_RIGHT,
                                220, 84, 110, 28, p,
                               (HMENU)(INT_PTR)IDC_TOP_K_EDIT, hInst, NULL);
    DatFont(topKEdit);

    // Nut tang giam so, gan vao o topKEdit
    HWND nutTangGiam = CreateWindowExW(0, UPDOWN_CLASSW, L"",
                                       WS_CHILD | WS_VISIBLE | UDS_SETBUDDYINT |
                                       UDS_ALIGNRIGHT | UDS_ARROWKEYS,
                                        314, 84, 16, 28, p, NULL, hInst, NULL);
    SendMessageW(nutTangGiam, UDM_SETBUDDY, (WPARAM)topKEdit, 0);
    SendMessageW(nutTangGiam, UDM_SETRANGE32, 1, 1000);

    TaoNut(p, IDC_BTN_XEM_TOP_K, L"Xem xếp hạng", 360, 82, 170);
    TaoNhan(p, L"Tra hạng MSSV", 550, 88, 100);
    maTraCuuHang = TaoO(p, IDC_MA_TRA_CUU_HANG, 650, 84, 145);
    TaoNut(p, IDC_BTN_TRA_CUU_HANG, L"Tra hạng", 810, 82, 120);

    bangXepHang = TaoBang(p, IDC_BANG_XEP_HANG,
                           L"Hạng", L"Mã sinh viên", L"Họ tên", L"Chuyên cần",
                           L"Giữa kỳ", L"Cuối kỳ", L"Tổng kết", 140);
    const int rongCot[] = {65, 130, 200, 145, 120, 120, 140};
    for (int i = 0; i < 7; i++) ListView_SetColumnWidth(bangXepHang, i, rongCot[i]);
}

void TaoTrangDiemSo(HWND p) {
    TaoTieuDeTrang(p, L"QUẢN LÝ ĐIỂM SỐ", L"Tổng kết = giữa kỳ 30% + cuối kỳ 50% + chuyên cần 20%.");
    TaoNhan(p, L"Mã sinh viên", 22, 88, 100);
    maNhapDiem = TaoO(p, IDC_MA_NHAP_DIEM, 126, 84, 150);
    TaoNhan(p, L"Giữa kỳ", 294, 88, 65);
    diemGiuaKy = TaoO(p, IDC_DIEM_GIUA_KY, 364, 84, 90);
    TaoNhan(p, L"Cuối kỳ", 474, 88, 65);
    diemCuoiKy = TaoO(p, IDC_DIEM_CUOI_KY, 544, 84, 90);
    TaoNut(p, IDC_BTN_CAP_NHAT_DIEM, L"Lưu điểm", 654, 82, 120);

    bangDiemSo = TaoBang(p, IDC_BANG_DIEM_SO,
                         L"Mã sinh viên", L"Họ tên", L"Giữa kỳ", L"Cuối kỳ",
                         L"Chuyên cần", L"Tổng kết", NULL, 140);
    ListView_SetColumnWidth(bangDiemSo, 0, 145);
    ListView_SetColumnWidth(bangDiemSo, 1, 220);
    ListView_SetColumnWidth(bangDiemSo, 2, 125);
    ListView_SetColumnWidth(bangDiemSo, 3, 125);
    ListView_SetColumnWidth(bangDiemSo, 4, 145);
    ListView_SetColumnWidth(bangDiemSo, 5, 145);
}

void TaoTrangQuanTri(HWND p) {
    TaoTieuDeTrang(p, L"CẤP TÀI KHOẢN",
                   L"Chọn vai trò gi\u1EA3ng vi\u00EAn hoặc sinh viên cho tài khoản mới.");
    TaoNhan(p, L"Tên đăng nhập", 22, 96, 130);
    tenTaiKhoanMoi = TaoO(p, IDC_TEN_TAI_KHOAN_MOI, 164, 92, 280);
    TaoNhan(p, L"Loại tài khoản", 22, 148, 130);
    loaiTaiKhoanMoi = CreateWindowExW(0, WC_COMBOBOXW, L"",
                                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
                                      164, 140, 280, 120, p,
                                      (HMENU)(INT_PTR)IDC_LOAI_TAI_KHOAN_MOI, hInst, NULL);
    SendMessageW(loaiTaiKhoanMoi, CB_ADDSTRING, 0, (LPARAM)L"Gi\u1EA3ng vi\u00EAn");
    SendMessageW(loaiTaiKhoanMoi, CB_ADDSTRING, 0, (LPARAM)L"Sinh viên");
    SendMessageW(loaiTaiKhoanMoi, CB_SETCURSEL, 0, 0);
    TaoNhan(p, L"Mật khẩu (ít nhất 8 ký tự)", 22, 196, 210);
    matKhauMoi = TaoO(p, IDC_MAT_KHAU_MOI, 240, 192, 280);
    SendMessageW(matKhauMoi, EM_SETPASSWORDCHAR, L'*', 0);
    TaoNhan(p, L"Xác nhận mật khẩu", 22, 248, 160);
    xacNhanMatKhauMoi = TaoO(p, IDC_XAC_NHAN_MAT_KHAU_MOI, 190, 244, 280);
    SendMessageW(xacNhanMatKhauMoi, EM_SETPASSWORDCHAR, L'*', 0);
    TaoNut(p, IDC_BTN_TAO_TAI_KHOAN, L"Cấp tài khoản", 22, 296, 150);
}

void AnThaoTacSinhVien() {
    const int controls[] = {
        IDC_MA_SV, IDC_HO_TEN, IDC_MA_LOP, IDC_BTN_THEM_SV,
        IDC_BTN_XOA_SV, IDC_BTN_SUA_SV, IDC_BTN_LUU_FILE,
        IDC_BTN_XUAT_BAO_CAO, IDC_MA_DIEM_DANH, IDC_NGAY_HOC,
        IDC_CO_MAT, IDC_BTN_LUU_DIEM_DANH, IDC_MA_NHAP_DIEM,
        IDC_DIEM_GIUA_KY, IDC_DIEM_CUOI_KY, IDC_BTN_CAP_NHAT_DIEM
    };
    HWND parentPages[] = {trang[0], trang[1], trang[3]};
    for (HWND page : parentPages) {
        if (!page) continue;
        for (int id : controls) {
            HWND control = GetDlgItem(page, id);
            if (control) EnableWindow(control, FALSE);
        }
    }
}

// ===== Tao toan bo giao dien =====

void TaoGiaoDien(HWND h) {
    cuaSo = h;
    for (int i = 0; i < 5; i++) trang[i] = NULL;

    nutDangXuat = TaoNut(h, IDC_BTN_DANG_XUAT, L"Đăng xuất", 0, 0, 100);

    tab = CreateWindowExW(0, WC_TABCONTROLW, L"",
                          WS_CHILD | WS_VISIBLE | TCS_FOCUSNEVER | TCS_FIXEDWIDTH,
                          0, 0, 0, 0, h, (HMENU)(INT_PTR)IDC_TAB, hInst, NULL);
    DatFont(tab);
    TabCtrl_SetItemSize(tab, 165, 34);

    // Them cac tab chuc nang
    TCITEMW muc = {0};
    muc.mask = TCIF_TEXT;

    muc.pszText = (wchar_t*)L"Sinh viên";
    TabCtrl_InsertItem(tab, 0, &muc);

    muc.pszText = (wchar_t*)L"Điểm danh";
    TabCtrl_InsertItem(tab, 1, &muc);

    muc.pszText = (wchar_t*)L"Xếp hạng";
    TabCtrl_InsertItem(tab, 2, &muc);

    muc.pszText = (wchar_t*)L"Điểm số";
    TabCtrl_InsertItem(tab, 3, &muc);
    if (gNguoiDungLaQuanTri) {
        muc.pszText = (wchar_t*)L"Quản trị tài khoản";
        TabCtrl_InsertItem(tab, 4, &muc);
    }

    const int soTrang = gNguoiDungLaQuanTri ? 5 : 4;
    // WS_EX_CONTROLPARENT de phim Tab chuyen duoc focus giua cac o nhap ben trong
    for (int i = 0; i < soTrang; i++) {
        trang[i] = CreateWindowExW(WS_EX_CONTROLPARENT, L"DA030Trang", L"",
                                   WS_CHILD | (i == 0 ? WS_VISIBLE : 0),
                                   0, 0, 0, 0, tab, NULL, hInst, NULL);
        DatFont(trang[i]);
    }

    // Dat cac control len tung trang
    TaoTrangSinhVien(trang[0]);
    TaoTrangDiemDanh(trang[1]);
    TaoTrangXepHang(trang[2]);
    TaoTrangDiemSo(trang[3]);
    if (gNguoiDungLaQuanTri) TaoTrangQuanTri(trang[4]);
    if (gNguoiDungLaSinhVien) AnThaoTacSinhVien();
}

// ===== Bo tri khi cua so doi kich thuoc =====

void BoTriCuaSo(HWND h) {
    RECT rc;
    GetClientRect(h, &rc);
    MoveWindow(nutDangXuat, rc.right - 118, 8, 100, 30, TRUE);
    MoveWindow(tab, 0, 44, rc.right, rc.bottom - 44, TRUE);

    // Vung ben trong tab (khong tinh hang tieu de tab)
    RECT vung;
    GetClientRect(tab, &vung);
    TabCtrl_AdjustRect(tab, FALSE, &vung);
    int rong = vung.right - vung.left;
    int cao = vung.bottom - vung.top;

    // Ba trang con lap day vung trong
    for (int i = 0; i < 5; i++) {
        if (trang[i]) MoveWindow(trang[i], vung.left, vung.top, rong, cao, TRUE);
    }

    // Ba bang gian theo kich thuoc cua so
    // Trang Sinh vien co 2 hang nut nen bang phai ha xuong thap hon
    HWND bang[4] = {bangSinhVien, bangDiemDanh, bangXepHang, bangDiemSo};
    int viTriY[4] = {176, 140, 140, 140};

    for (int i = 0; i < 4; i++) {
        MoveWindow(bang[i], 18, viTriY[i], rong - 36, cao - viTriY[i] - 30, TRUE);
    }
}

// ===== An hien trang theo tab duoc chon =====

void HienTrang(int chiSo) {
    for (int i = 0; i < 5; i++) {
        if (!trang[i]) continue;
        if (i == chiSo) ShowWindow(trang[i], SW_SHOW);
        else ShowWindow(trang[i], SW_HIDE);
    }
}

// Xu ly su kien cua tung trang
LRESULT CALLBACK XuLyTrang(HWND h, UINT thongDiep, WPARAM wParam, LPARAM lParam) {
    // Nen trang sang de bang va cac o nhap co phan cap ro rang.
    if (thongDiep == WM_ERASEBKGND) {
        RECT rc;
        GetClientRect(h, &rc);
        HDC dc = (HDC)wParam;
        FillRect(dc, &rc, GetSysColorBrush(COLOR_WINDOW));
        RECT dauTrang = {0, 0, rc.right, 68};
        HBRUSH nenDau = CreateSolidBrush(RGB(239, 245, 252));
        FillRect(dc, &dauTrang, nenDau);
        DeleteObject(nenDau);
        RECT vach = {0, 67, rc.right, 69};
        HBRUSH mauVach = CreateSolidBrush(RGB(202, 218, 237));
        FillRect(dc, &vach, mauVach);
        DeleteObject(mauVach);
        return 1;
    }

    // Nhan dung mau chu dam, nen trong suot tren trang trang.
    if (thongDiep == WM_CTLCOLORSTATIC) {
        SetTextColor((HDC)wParam, RGB(36, 53, 76));
        SetBkMode((HDC)wParam, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }

    // Nut nam trong trang nen thong diep gui toi trang
    if (thongDiep == WM_COMMAND) {
        XuLyLenhNut(LOWORD(wParam), HIWORD(wParam));
        return 0;
    }

    return DefWindowProcW(h, thongDiep, wParam, lParam);
}

// Xu ly su kien cua cua so chinh
LRESULT CALLBACK XuLyCuaSo(HWND h, UINT thongDiep, WPARAM wParam, LPARAM lParam) {
    if (thongDiep == WM_CREATE) {
        HMENU menu = CreateMenu();
        HMENU menuTaiKhoan = CreatePopupMenu();
        if (menu && menuTaiKhoan) {
            AppendMenuW(menuTaiKhoan, MF_STRING, IDC_MENU_DANG_XUAT, L"Đăng xuất");
            AppendMenuW(menu, MF_POPUP, (UINT_PTR)menuTaiKhoan, L"Tài khoản");
            SetMenu(h, menu);
        }
        TaoGiaoDien(h);
        return 0;
    }

    if (thongDiep == WM_SIZE) {
        BoTriCuaSo(h);
        return 0;
    }

    // Khong cho thu nho qua 850 x 560
    if (thongDiep == WM_GETMINMAXINFO) {
        MINMAXINFO* info = (MINMAXINFO*)lParam;
        info->ptMinTrackSize.x = 900;
        info->ptMinTrackSize.y = 620;
        return 0;
    }

    // Doi tab
    if (thongDiep == WM_NOTIFY) {
        NMHDR* nm = (NMHDR*)lParam;
        if (nm->hwndFrom == tab && nm->code == TCN_SELCHANGE) {
            HienTrang(TabCtrl_GetCurSel(tab));
            return 0;
        }
    }

    if (thongDiep == WM_COMMAND) {
        if ((LOWORD(wParam) == IDC_MENU_DANG_XUAT && HIWORD(wParam) == 0) ||
            (LOWORD(wParam) == IDC_BTN_DANG_XUAT && HIWORD(wParam) == BN_CLICKED)) {
            if (HoiXacNhan(L"Bạn muốn đăng xuất và quay lại màn hình đăng nhập?")) {
                gYeuCauDangXuat = true;
                DestroyWindow(h);
            }
            return 0;
        }
        XuLyLenhNut(LOWORD(wParam), HIWORD(wParam));
        return 0;
    }

    if (thongDiep == WM_DESTROY) {
        HMENU menu = GetMenu(h);
        if (menu) {
            SetMenu(h, NULL);
            DestroyMenu(menu);
        }
        cuaSo = NULL;
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(h, thongDiep, wParam, lParam);
}

// ===== Dang ky lop cua so =====

void DangKyLop() {
    WNDCLASSEXW lop = {0};
    lop.cbSize = sizeof(lop);
    lop.hInstance = hInst;
    lop.hCursor = LoadCursorW(NULL, IDC_ARROW);
    lop.hbrBackground = NULL;

    // Lop cho cua so chinh
    lop.lpfnWndProc = XuLyCuaSo;
    lop.lpszClassName = L"DA030MainForm";
    lop.style = CS_HREDRAW | CS_VREDRAW;
    RegisterClassExW(&lop);

    // Lop cho cac trang con trong tab
    lop.lpfnWndProc = XuLyTrang;
    lop.lpszClassName = L"DA030Trang";
    lop.style = 0;
    RegisterClassExW(&lop);
}

// ===== Ham main =====

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
    _In_ PWSTR lpCmdLine, _In_ int nShowCmd) {
    hInst = hInstance;

    KhoiTaoThuVien();
    gFont = TaoFont();
    gFontTieuDeTrang = CreateFontW(20, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                   L"Segoe UI");

    DangKyLop();
    MSG msg;
    bool daKhoiTaoDuLieu = false;
    int ketQua = 0;
    while (true) {
        if (!HienDangNhap(hInstance)) break;

        gNguoiDungLaQuanTri = DangNhapLaQuanTri();
        gNguoiDungLaSinhVien = DangNhapLaSinhVien();
        if (!daKhoiTaoDuLieu) {
            KhoiTaoDuLieu();
            daKhoiTaoDuLieu = true;
        }

        gYeuCauDangXuat = false;
        cuaSo = CreateWindowExW(0, L"DA030MainForm",
                                L"DA-030 - Điểm danh và xếp hạng học tập",
                                WS_OVERLAPPEDWINDOW,
                                CW_USEDEFAULT, CW_USEDEFAULT, 1120, 760,
                                NULL, NULL, hInst, NULL);
        if (cuaSo == NULL) {
            ketQua = 1;
            break;
        }

        CanGiuaCuaSo(cuaSo);
        ShowWindow(cuaSo, nShowCmd);
        UpdateWindow(cuaSo);

        while (GetMessageW(&msg, NULL, 0, 0) > 0) {
            bool daXuLyThongDiep = false;
            HWND controlDangChon = GetFocus();
            for (int i = 0; i < 5; i++) {
                if (trang[i] && controlDangChon &&
                    IsChild(trang[i], controlDangChon)) {
                    daXuLyThongDiep = IsDialogMessageW(trang[i], &msg) != FALSE;
                    break;
                }
            }
            if (!daXuLyThongDiep) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        while (PeekMessageW(&msg, NULL, WM_QUIT, WM_QUIT, PM_REMOVE)) {}

        gNguoiDungLaQuanTri = false;
        gNguoiDungLaSinhVien = false;
        DangXuat();
        if (!gYeuCauDangXuat) break;
    }

    if (gFontTieuDeTrang) DeleteObject(gFontTieuDeTrang);
    if (gFont) DeleteObject(gFont);
    giaiPhongCayAVL(caySinhVien);
    return ketQua;
}
