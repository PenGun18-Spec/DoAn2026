// Dieu phoi chuc nang duoc goi tu cac nut bam

#include "functions.h"

void XuLyLenhNut(WORD id, WORD thongBao) {
    if (thongBao != BN_CLICKED) return;

    if (gNguoiDungLaSinhVien && id != IDC_BTN_DOC_FILE &&
        id != IDC_BTN_XEM_TOP_K && id != IDC_BTN_TRA_CUU_HANG) return;

    if (id == IDC_BTN_THEM_SV) ThemSinhVien();
    else if (id == IDC_BTN_XOA_SV) XoaSinhVien();
    else if (id == IDC_BTN_SUA_SV) SuaSinhVien();
    else if (id == IDC_BTN_LUU_FILE) LuuFile();
    else if (id == IDC_BTN_DOC_FILE) DocFile();
    else if (id == IDC_BTN_XUAT_BAO_CAO) XuatBaoCao();
    else if (id == IDC_BTN_LUU_DIEM_DANH) LuuDiemDanh();
    else if (id == IDC_BTN_XEM_TOP_K) XemXepHang();
    else if (id == IDC_BTN_TRA_CUU_HANG) TraCuuHangSinhVien();
    else if (id == IDC_BTN_CAP_NHAT_DIEM) CapNhatDiem();
    else if (id == IDC_BTN_TAO_TAI_KHOAN && gNguoiDungLaQuanTri) {
        wchar_t ten[128] = {};
        wchar_t matKhau[128] = {};
        wchar_t xacNhan[128] = {};
        wchar_t loi[256] = {};
        LRESULT luaChon = SendMessageW(loaiTaiKhoanMoi, CB_GETCURSEL, 0, 0);
        VaiTroTaiKhoan vaiTro = luaChon == 1
                                    ? VaiTroTaiKhoan::SinhVien
                                    : VaiTroTaiKhoan::GiangVien;
        GetWindowTextW(tenTaiKhoanMoi, ten, 128);
        GetWindowTextW(matKhauMoi, matKhau, 128);
        GetWindowTextW(xacNhanMatKhauMoi, xacNhan, 128);

        if (!TaoTaiKhoanChoAdmin(ten, matKhau, xacNhan, vaiTro, loi, 256)) {
            MessageBoxW(cuaSo, loi, L"Không thể cấp tài khoản", MB_OK | MB_ICONWARNING);
            SecureZeroMemory(matKhau, sizeof(matKhau));
            SecureZeroMemory(xacNhan, sizeof(xacNhan));
            return;
        }

        SetWindowTextW(tenTaiKhoanMoi, L"");
        SetWindowTextW(matKhauMoi, L"");
        SetWindowTextW(xacNhanMatKhauMoi, L"");
        SendMessageW(loaiTaiKhoanMoi, CB_SETCURSEL, 0, 0);
        SecureZeroMemory(matKhau, sizeof(matKhau));
        SecureZeroMemory(xacNhan, sizeof(xacNhan));
        MessageBoxW(cuaSo,
                    vaiTro == VaiTroTaiKhoan::SinhVien
                        ? L"Đã cấp tài khoản sinh viên."
                        : L"Đã cấp tài khoản gi\u1EA3ng vi\u00EAn.",
                    L"Thành công", MB_OK | MB_ICONINFORMATION);
    }
}
