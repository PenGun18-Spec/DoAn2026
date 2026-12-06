#include "account.h"

#include <windows.h>
#include <bcrypt.h>
#include <stdio.h>
#include <wchar.h>

#include <string>
#include <vector>

#pragma comment(lib, "bcrypt.lib")

namespace {

const wchar_t* const TEN_FILE_TAI_KHOAN = L"taikhoan.txt";
const wchar_t* const TEN_TAI_KHOAN_QUAN_TRI = L"admin";
const wchar_t* const MAT_KHAU_QUAN_TRI = L"123456";
const ULONG DO_DAI_SALT = 16;
const ULONG DO_DAI_HASH = 32;
const ULONG SO_VONG_HASH = 100000;

std::wstring DuongDanFileTaiKhoan() {
    wchar_t exe[MAX_PATH] = {};
    DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return TEN_FILE_TAI_KHOAN;

    wchar_t* cuoi = wcsrchr(exe, L'\\');
    if (cuoi) *(cuoi + 1) = L'\0';
    return std::wstring(exe) + TEN_FILE_TAI_KHOAN;
}

bool TenHopLe(const wchar_t* ten) {
    if (!ten) return false;
    size_t n = wcslen(ten);
    if (n < 3 || n > 32) return false;
    for (size_t i = 0; i < n; ++i) {
        wchar_t c = ten[i];
        bool hopLe = (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
                     (c >= L'0' && c <= L'9') || c == L'_' || c == L'-' || c == L'.';
        if (!hopLe) return false;
    }
    return true;
}

int GiaTriHex(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    return -1;
}

std::wstring MaHoaHex(const unsigned char* data, size_t n) {
    static const wchar_t chuSo[] = L"0123456789abcdef";
    std::wstring out;
    out.reserve(n * 2);
    for (size_t i = 0; i < n; ++i) {
        out.push_back(chuSo[data[i] >> 4]);
        out.push_back(chuSo[data[i] & 0x0F]);
    }
    return out;
}

bool GiaiMaHex(const wchar_t* text, unsigned char* out, size_t doDai) {
    if (!text || wcslen(text) != doDai * 2) return false;
    for (size_t i = 0; i < doDai; ++i) {
        int hi = GiaTriHex(text[i * 2]);
        int lo = GiaTriHex(text[i * 2 + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = static_cast<unsigned char>((hi << 4) | lo);
    }
    return true;
}

bool TaoHash(const wchar_t* matKhau, const unsigned char* salt,
             unsigned char* hash) {
    BCRYPT_ALG_HANDLE alg = NULL;
    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &alg, BCRYPT_SHA256_ALGORITHM, NULL, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (status < 0) return false;

    ULONG bytes = static_cast<ULONG>(wcslen(matKhau) * sizeof(wchar_t));
    status = BCryptDeriveKeyPBKDF2(
        alg, reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(matKhau)), bytes,
        const_cast<PUCHAR>(salt), DO_DAI_SALT, SO_VONG_HASH,
        hash, DO_DAI_HASH, 0);
    BCryptCloseAlgorithmProvider(alg, 0);
    return status >= 0;
}

bool TimTaiKhoan(const wchar_t* ten, unsigned char* salt, unsigned char* hash,
                 VaiTroTaiKhoan* vaiTro) {
    FILE* f = NULL;
    std::wstring path = DuongDanFileTaiKhoan();
    if (_wfopen_s(&f, path.c_str(), L"r, ccs=UTF-8") != 0 || !f) return false;

    wchar_t line[256] = {};
    bool found = false;
    while (fgetws(line, static_cast<int>(sizeof(line) / sizeof(line[0])), f)) {
        size_t len = wcslen(line);
        while (len && (line[len - 1] == L'\r' || line[len - 1] == L'\n')) line[--len] = L'\0';

        wchar_t* ctx = NULL;
        wchar_t* savedTen = wcstok_s(line, L"|", &ctx);
        wchar_t* savedSalt = wcstok_s(NULL, L"|", &ctx);
        wchar_t* savedHash = wcstok_s(NULL, L"|", &ctx);
        wchar_t* savedRole = wcstok_s(NULL, L"|", &ctx);
        if (!savedTen || !savedSalt || !savedHash || wcscmp(savedTen, ten) != 0) continue;

        if (GiaiMaHex(savedSalt, salt, DO_DAI_SALT) &&
            GiaiMaHex(savedHash, hash, DO_DAI_HASH)) {
            if (!savedRole || wcscmp(savedRole, L"giangvien") == 0) {
                if (vaiTro) *vaiTro = VaiTroTaiKhoan::GiangVien;
            } else if (wcscmp(savedRole, L"sinhvien") == 0) {
                if (vaiTro) *vaiTro = VaiTroTaiKhoan::SinhVien;
            } else {
                continue;
            }
            found = true;
            break;
        }
    }

    fclose(f);
    return found;
}

void DatLoi(wchar_t* loi, size_t capacity, const wchar_t* text) {
    if (loi && capacity) wcscpy_s(loi, capacity, text);
}

}  // namespace

bool TaoTaiKhoanChoAdmin(const wchar_t* ten, const wchar_t* matKhau,
                         const wchar_t* xacNhan, VaiTroTaiKhoan vaiTro,
                         wchar_t* loi, size_t kichThuocLoi) {
    if (!DangNhapLaQuanTri()) {
        DatLoi(loi, kichThuocLoi, L"Chỉ quản trị viên mới được cấp tài khoản.");
        return false;
    }
    if (!TenHopLe(ten)) {
        DatLoi(loi, kichThuocLoi,
               L"Tên đăng nhập cần dài 3-32 ký tự, chỉ gồm chữ không dấu, số, dấu chấm, gạch ngang hoặc gạch dưới.");
        return false;
    }
    if (!matKhau || wcslen(matKhau) < 8) {
        DatLoi(loi, kichThuocLoi, L"Mật khẩu phải có ít nhất 8 ký tự.");
        return false;
    }
    if (!xacNhan || wcscmp(matKhau, xacNhan) != 0) {
        DatLoi(loi, kichThuocLoi, L"Mật khẩu xác nhận không khớp.");
        return false;
    }
    if (vaiTro != VaiTroTaiKhoan::GiangVien &&
        vaiTro != VaiTroTaiKhoan::SinhVien) {
        DatLoi(loi, kichThuocLoi, L"Loại tài khoản không hợp lệ.");
        return false;
    }

    unsigned char saltCu[DO_DAI_SALT] = {};
    unsigned char hashCu[DO_DAI_HASH] = {};
    if (TimTaiKhoan(ten, saltCu, hashCu, NULL)) {
        DatLoi(loi, kichThuocLoi, L"Tên đăng nhập này đã được sử dụng.");
        return false;
    }

    unsigned char salt[DO_DAI_SALT] = {};
    unsigned char hash[DO_DAI_HASH] = {};
    if (BCryptGenRandom(NULL, salt, DO_DAI_SALT, BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0 ||
        !TaoHash(matKhau, salt, hash)) {
        DatLoi(loi, kichThuocLoi, L"Không tạo được mã bảo vệ mật khẩu.");
        return false;
    }

    FILE* f = NULL;
    std::wstring path = DuongDanFileTaiKhoan();
    if (_wfopen_s(&f, path.c_str(), L"a, ccs=UTF-8") != 0 || !f) {
        DatLoi(loi, kichThuocLoi, L"Không mở được taikhoan.txt để lưu tài khoản.");
        return false;
    }

    std::wstring saltHex = MaHoaHex(salt, DO_DAI_SALT);
    std::wstring hashHex = MaHoaHex(hash, DO_DAI_HASH);
    const wchar_t* roleText = vaiTro == VaiTroTaiKhoan::SinhVien
                                  ? L"sinhvien" : L"giangvien";
    bool saved = fwprintf(f, L"%s|%s|%s|%s\n", ten, saltHex.c_str(),
                          hashHex.c_str(), roleText) > 0;
    if (fclose(f) != 0) saved = false;
    if (!saved) {
        DatLoi(loi, kichThuocLoi, L"Không ghi được tài khoản vào taikhoan.txt.");
        return false;
    }

    DatLoi(loi, kichThuocLoi, L"");
    return true;
}

bool XacThucTaiKhoan(const wchar_t* ten, const wchar_t* matKhau,
                     VaiTroTaiKhoan* vaiTro) {
    if (XacThucQuanTri(ten, matKhau)) {
        if (vaiTro) *vaiTro = VaiTroTaiKhoan::QuanTri;
        return true;
    }
    if (!TenHopLe(ten) || !matKhau || !matKhau[0]) return false;

    unsigned char salt[DO_DAI_SALT] = {};
    unsigned char expected[DO_DAI_HASH] = {};
    unsigned char actual[DO_DAI_HASH] = {};
    VaiTroTaiKhoan role = VaiTroTaiKhoan::GiangVien;
    if (!TimTaiKhoan(ten, salt, expected, &role) ||
        !TaoHash(matKhau, salt, actual)) return false;

    unsigned char diff = 0;
    for (size_t i = 0; i < DO_DAI_HASH; ++i) diff |= expected[i] ^ actual[i];
    if (diff != 0) return false;
    if (vaiTro) *vaiTro = role;
    return true;
}

bool XacThucQuanTri(const wchar_t* ten, const wchar_t* matKhau) {
    return ten && matKhau &&
           wcscmp(ten, TEN_TAI_KHOAN_QUAN_TRI) == 0 &&
           wcscmp(matKhau, MAT_KHAU_QUAN_TRI) == 0;
}
