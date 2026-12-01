# DA-030 - Quản lý sinh viên

Ứng dụng desktop C++ Win32 để quản lý sinh viên, điểm danh và điểm số.

## Chức năng

- Quản lý hồ sơ sinh viên
- Điểm danh và theo dõi kết quả học tập
- Xếp hạng, lưu dữ liệu và xuất báo cáo
- Admin cấp tài khoản giảng viên
- Đăng xuất và quay lại màn hình đăng nhập

## Tệp chính

| Tệp | Nội dung |
|---|---|
| `Main.cpp` | Giao diện và cửa sổ chính |
| `button_actions.cpp` | Điều phối nút bấm |
| `setting.cpp` | Chức năng sinh viên, điểm danh, điểm số |
| `cautruc.cpp` | Danh sách và cây AVL |
| `fileio.cpp` | Đọc, lưu dữ liệu và xuất báo cáo |
| `login.cpp`, `account.cpp` | Đăng nhập và tài khoản |
| `models.h`, `functions.h` | Khai báo struct và hàm |

## Chạy ứng dụng

1. Mở `DA030.sln` bằng Visual Studio 2022.
2. Chọn `Debug | x64`, nhấn **F5**.

## Tài khoản

- Tài khoản demo admin: `admin` / `123456`.
- Chỉ admin mới thấy mục cấp tài khoản.
- Tài khoản được lưu trong `taikhoan.txt` cạnh file `.exe`; mật khẩu được băm, không lưu dạng rõ.
- Đổi mật khẩu demo trước khi phát hành ứng dụng.
