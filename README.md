# DA-030 - Quản lý sinh viên

Ứng dụng desktop C++ Win32 để quản lý sinh viên, điểm danh và điểm số.

## Chức năng

- Quản lý hồ sơ sinh viên
- Điểm danh và theo dõi kết quả học tập
- Xếp hạng, lưu dữ liệu và xuất báo cáo
- Quản trị viên cấp tài khoản giảng viên hoặc sinh viên
- Tài khoản sinh viên chỉ xem dữ liệu; không thể thêm, sửa, xóa, lưu hay xuất báo cáo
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

Có thể biên dịch bằng CMake trên Windows:

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

## Tài khoản

- Tài khoản demo admin: `admin` / `123456`.
- Chỉ quản trị viên mới thấy mục cấp tài khoản. Khi tạo tài khoản, chọn vai trò **Giảng viên** hoặc **Sinh viên**.
- Giảng viên có quyền quản lý dữ liệu. Sinh viên chỉ xem danh sách, điểm danh, điểm số và xếp hạng dùng chung; hiện chưa lọc dữ liệu theo từng mã sinh viên.
- Tài khoản được lưu trong `taikhoan.txt` cạnh file `.exe`; mật khẩu được băm, không lưu dạng rõ. Tài khoản cũ chưa có thông tin vai trò được xem là giảng viên.
- Đổi mật khẩu demo trước khi phát hành ứng dụng.

## Tệp dữ liệu

- `sinhvien.txt`: danh sách sinh viên và điểm số.
- `diemdanh.txt`: lịch sử điểm danh.
- `baocao.txt`: báo cáo được tạo khi xuất báo cáo.
- Các tệp dữ liệu này được đọc/ghi trong thư mục làm việc của ứng dụng.
