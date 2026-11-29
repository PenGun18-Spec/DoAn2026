#include "login.h"

#include "account.h"

namespace {

const wchar_t* const TEN_LOP_DANG_NHAP = L"DA030LoginWindow";
const int IDC_LOGIN_TEN = 501;
const int IDC_LOGIN_MAT_KHAU = 502;
const int IDC_LOGIN_XAC_NHAN = 503;
const int IDC_LOGIN_CHINH = 504;
const int IDC_LOGIN_DANG_KY = 505;

HWND gCuaSoDangNhap = NULL;
HWND gNhanTieuDe = NULL;
HWND gNhanUsername = NULL;
HWND gNhanPassword = NULL;
HWND gOUsername = NULL;
HWND gOPassword = NULL;
HWND gOConfirm = NULL;
HWND gNhanConfirm = NULL;
HWND gNutChinh = NULL;
HWND gNutDangKy = NULL;
bool gDangNhapThanhCong = false;
bool gDangOManDangKy = false;
wchar_t gTenAdmin[128] = {};
wchar_t gMatKhauAdmin[128] = {};
HFONT gFontLogin = NULL;
HFONT gFontTieuDeLogin = NULL;

HWND TaoControlLogin(HWND cha, const wchar_t* lop, const wchar_t* chu,
                     DWORD style, int x, int y, int rong, int cao, int id = 0) {
    HWND h = CreateWindowExW(0, lop, chu, WS_CHILD | WS_VISIBLE | style,
                             x, y, rong, cao, cha,
                             id ? (HMENU)(INT_PTR)id : NULL,
                             GetModuleHandleW(NULL), NULL);
    if (h) SendMessageW(h, WM_SETFONT,
                         (WPARAM)(gFontLogin ? gFontLogin : GetStockObject(DEFAULT_GUI_FONT)), TRUE);
    return h;
}

void DatCheDoDangNhap() {
    gDangOManDangKy = false;
    SetWindowTextW(gCuaSoDangNhap, L"DA-030 - Đăng nhập");
    SetWindowTextW(gNhanTieuDe, L"ĐĂNG NHẬP HỆ THỐNG");
    SetWindowTextW(gNhanUsername, L"Tên đăng nhập");
    SetWindowTextW(gNhanPassword, L"Mật khẩu");
    ShowWindow(gNhanConfirm, SW_HIDE);
    ShowWindow(gOConfirm, SW_HIDE);
    SetWindowTextW(gNutChinh, L"Đăng nhập");
    SetWindowTextW(gNutDangKy, L"Cấp tài khoản");
    SetFocus(gOUsername);
}

void DatCheDoDangKy() {
    gDangOManDangKy = true;
    SetWindowTextW(gCuaSoDangNhap, L"DA-030 - Cấp tài khoản");
    SetWindowTextW(gNhanTieuDe, L"CẤP TÀI KHOẢN NGƯỜI DÙNG");
    SetWindowTextW(gNhanUsername, L"Tên tài khoản mới");
    SetWindowTextW(gNhanPassword, L"Mật khẩu mới");
    ShowWindow(gNhanConfirm, SW_SHOW);
    ShowWindow(gOConfirm, SW_SHOW);
    SetWindowTextW(gNutChinh, L"Tạo tài khoản");
    SetWindowTextW(gNutDangKy, L"Quay lại đăng nhập");
    SetFocus(gOUsername);
}

void XuLyNutChinh() {
    wchar_t ten[128] = {};
    wchar_t matKhau[128] = {};
    wchar_t xacNhan[128] = {};
    GetWindowTextW(GetDlgItem(gCuaSoDangNhap, IDC_LOGIN_TEN), ten, 128);
    GetWindowTextW(GetDlgItem(gCuaSoDangNhap, IDC_LOGIN_MAT_KHAU), matKhau, 128);

    if (gDangOManDangKy) {
        GetWindowTextW(GetDlgItem(gCuaSoDangNhap, IDC_LOGIN_XAC_NHAN), xacNhan, 128);
        wchar_t loi[256] = {};
        if (!TaoTaiKhoan(gTenAdmin, gMatKhauAdmin,
                         ten, matKhau, xacNhan, loi, 256)) {
            MessageBoxW(gCuaSoDangNhap, loi, L"Không thể tạo tài khoản",
                        MB_OK | MB_ICONWARNING);
            return;
        }

        MessageBoxW(gCuaSoDangNhap,
                    L"Tạo tài khoản thành công. Bạn có thể đăng nhập ngay.",
                    L"Đăng ký hoàn tất", MB_OK | MB_ICONINFORMATION);
        SetWindowTextW(GetDlgItem(gCuaSoDangNhap, IDC_LOGIN_MAT_KHAU), L"");
        SetWindowTextW(GetDlgItem(gCuaSoDangNhap, IDC_LOGIN_XAC_NHAN), L"");
        SecureZeroMemory(gMatKhauAdmin, sizeof(gMatKhauAdmin));
        gTenAdmin[0] = L'\0';
        DatCheDoDangNhap();
        return;
    }

    if (XacThucTaiKhoan(ten, matKhau)) {
        gDangNhapThanhCong = true;
        DestroyWindow(gCuaSoDangNhap);
        return;
    }

    MessageBoxW(gCuaSoDangNhap,
                L"Tên đăng nhập hoặc mật khẩu không đúng.",
                L"Đăng nhập thất bại", MB_OK | MB_ICONWARNING);
    HWND oMatKhau = GetDlgItem(gCuaSoDangNhap, IDC_LOGIN_MAT_KHAU);
    SetFocus(oMatKhau);
    SendMessageW(oMatKhau, EM_SETSEL, 0, -1);
}

LRESULT CALLBACK XuLyCuaSoDangNhap(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_ERASEBKGND: {
        RECT rc;
        GetClientRect(h, &rc);
        FillRect((HDC)wParam, &rc, GetSysColorBrush(COLOR_WINDOW));
        RECT accent = {0, 0, rc.right, 6};
        HBRUSH brush = CreateSolidBrush(RGB(34, 115, 190));
        FillRect((HDC)wParam, &accent, brush);
        DeleteObject(brush);
        return 1;
    }

    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wParam;
        SetTextColor(dc, (HWND)lParam == gNhanTieuDe
                             ? RGB(29, 78, 125) : RGB(48, 62, 78));
        SetBkMode(dc, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }

    case WM_CREATE:
        gNhanTieuDe = TaoControlLogin(h, L"STATIC", L"ĐĂNG NHẬP HỆ THỐNG",
                                      SS_CENTER, 35, 24, 350, 34);
        if (gFontTieuDeLogin)
            SendMessageW(gNhanTieuDe, WM_SETFONT, (WPARAM)gFontTieuDeLogin, TRUE);
        gNhanUsername = TaoControlLogin(h, L"STATIC", L"Tên đăng nhập",
                                       0, 38, 80, 160, 24);
        gOUsername = TaoControlLogin(h, L"EDIT", L"",
                                     WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL,
                                     38, 104, 344, 30, IDC_LOGIN_TEN);
        gNhanPassword = TaoControlLogin(h, L"STATIC", L"Mật khẩu",
                                        0, 38, 151, 160, 24);
        gOPassword = TaoControlLogin(h, L"EDIT", L"",
                                     WS_TABSTOP | WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL,
                                     38, 175, 344, 30, IDC_LOGIN_MAT_KHAU);
        gNhanConfirm = TaoControlLogin(h, L"STATIC", L"Nhập lại mật khẩu",
                                       0, 38, 216, 160, 24);
        gOConfirm = TaoControlLogin(h, L"EDIT", L"",
                                    WS_TABSTOP | WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL,
                                    38, 240, 344, 30, IDC_LOGIN_XAC_NHAN);
        gNutChinh = TaoControlLogin(h, L"BUTTON", L"Đăng nhập",
                                    WS_TABSTOP | BS_DEFPUSHBUTTON,
                                    38, 292, 165, 36, IDC_LOGIN_CHINH);
        gNutDangKy = TaoControlLogin(h, L"BUTTON", L"Cấp tài khoản",
                                     WS_TABSTOP | BS_PUSHBUTTON,
                                     217, 292, 165, 36, IDC_LOGIN_DANG_KY);
        TaoControlLogin(h, L"STATIC", L"Quyền cấp tài khoản chỉ dành cho quản trị viên.",
                        SS_CENTER, 25, 338, 370, 24);
        ShowWindow(gNhanConfirm, SW_HIDE);
        ShowWindow(gOConfirm, SW_HIDE);
        SetFocus(gOUsername);
        return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_LOGIN_CHINH &&
            (HIWORD(wParam) == BN_CLICKED || HIWORD(wParam) == 0)) {
            XuLyNutChinh();
            return 0;
        }
        if (LOWORD(wParam) == IDC_LOGIN_DANG_KY && HIWORD(wParam) == BN_CLICKED) {
            if (gDangOManDangKy) {
                SecureZeroMemory(gMatKhauAdmin, sizeof(gMatKhauAdmin));
                gTenAdmin[0] = L'\0';
                DatCheDoDangNhap();
            } else {
                wchar_t ten[128] = {};
                wchar_t matKhau[128] = {};
                GetWindowTextW(GetDlgItem(h, IDC_LOGIN_TEN), ten, 128);
                GetWindowTextW(GetDlgItem(h, IDC_LOGIN_MAT_KHAU), matKhau, 128);
                if (!XacThucQuanTri(ten, matKhau)) {
                    MessageBoxW(h, L"Chỉ quản trị viên mới được cấp tài khoản.\n"
                                   L"Hãy nhập thông tin quản trị viên trước.",
                                L"Không đủ quyền", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                wcscpy_s(gTenAdmin, ten);
                wcscpy_s(gMatKhauAdmin, matKhau);
                SetWindowTextW(GetDlgItem(h, IDC_LOGIN_TEN), L"");
                SetWindowTextW(GetDlgItem(h, IDC_LOGIN_MAT_KHAU), L"");
                DatCheDoDangKy();
            }
            return 0;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(h);
        return 0;

    case WM_DESTROY:
        SecureZeroMemory(gMatKhauAdmin, sizeof(gMatKhauAdmin));
        gTenAdmin[0] = L'\0';
        gCuaSoDangNhap = NULL;
        return 0;
    }

    return DefWindowProcW(h, msg, wParam, lParam);
}

}  // namespace

bool HienDangNhap(HINSTANCE hInstance) {
    gDangNhapThanhCong = false;
    gFontLogin = CreateFontW(17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    gFontTieuDeLogin = CreateFontW(23, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.hInstance = hInstance;
    wc.lpfnWndProc = XuLyCuaSoDangNhap;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    wc.lpszClassName = TEN_LOP_DANG_NHAP;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        MessageBoxW(NULL, L"Không tạo được cửa sổ đăng nhập.", L"Lỗi",
                    MB_OK | MB_ICONERROR);
        return false;
    }

    gCuaSoDangNhap = CreateWindowExW(
        WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT,
        TEN_LOP_DANG_NHAP, L"DA-030 - Đăng nhập",
        WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 430, 405,
        NULL, NULL, hInstance, NULL);
    if (!gCuaSoDangNhap) {
        if (gFontLogin) DeleteObject(gFontLogin);
        if (gFontTieuDeLogin) DeleteObject(gFontTieuDeLogin);
        gFontLogin = NULL;
        gFontTieuDeLogin = NULL;
        return false;
    }

    RECT rc = {};
    GetWindowRect(gCuaSoDangNhap, &rc);
    int x = (GetSystemMetrics(SM_CXSCREEN) - (rc.right - rc.left)) / 2;
    int y = (GetSystemMetrics(SM_CYSCREEN) - (rc.bottom - rc.top)) / 2;
    SetWindowPos(gCuaSoDangNhap, NULL, x, y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
    UpdateWindow(gCuaSoDangNhap);

    MSG msg = {};
    while (gCuaSoDangNhap && GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (!IsDialogMessageW(gCuaSoDangNhap, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    UnregisterClassW(TEN_LOP_DANG_NHAP, hInstance);
    if (gFontLogin) DeleteObject(gFontLogin);
    if (gFontTieuDeLogin) DeleteObject(gFontTieuDeLogin);
    gFontLogin = NULL;
    gFontTieuDeLogin = NULL;
    return gDangNhapThanhCong;
}
