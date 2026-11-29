#pragma once

#include <stddef.h>

bool TaoTaiKhoan(const wchar_t* tenAdmin, const wchar_t* matKhauAdmin,
                 const wchar_t* ten, const wchar_t* matKhau,
                 const wchar_t* xacNhan, wchar_t* loi, size_t kichThuocLoi);
bool XacThucTaiKhoan(const wchar_t* ten, const wchar_t* matKhau);
bool XacThucQuanTri(const wchar_t* ten, const wchar_t* matKhau);
