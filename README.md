# Hệ thống quản lý thư viện

Ứng dụng desktop C++17/Qt 6 Widgets, lưu dữ liệu trực tiếp trong các tệp CSV ở `data` của thư mục dự án. Giao diện gồm màn hình đăng nhập và dashboard có thanh điều hướng, bảng dữ liệu và hộp thoại thao tác.

## Chức năng

- Đăng nhập, phân quyền thủ thư và độc giả.
- Vai trò được xác định từ tài khoản trong `accounts.csv`; form đăng nhập không cần chọn vai trò.
- Nút đăng xuất ở góc trên bên phải; sau khi đăng xuất, ứng dụng trở lại màn hình đăng nhập.
- Tra cứu sách; thủ thư thêm, sửa và ngừng lưu hành sách.
- Quản lý hồ sơ độc giả; khi tạo hồ sơ, thủ thư tự đặt username và mật khẩu, username được kiểm tra trùng.
- Lập phiếu mượn với hạn trả tùy chọn; thay hạn cho một phiếu hoặc tất cả phiếu đang mượn.
- Chặn mượn khi hết sách, độc giả có phiếu quá hạn hoặc đã mượn tối đa 5 quyển.
- Thống kê sách sẵn có, phiếu đang mượn và phiếu quá hạn.
- Ghi dữ liệu CSV qua tệp tạm rồi thay tệp chính.

## Tài khoản mẫu

- Thủ thư: `admin` / `admin123`
- Độc giả: dùng username và mật khẩu do thủ thư tạo trong hồ sơ độc giả.

## Biên dịch và chạy trên Windows

Cần CMake, MinGW tương thích với bộ Qt 6 và Qt 6 Widgets. CMake tìm Qt tại `E:/Qt/6.11.2/mingw_64` và tự gọi `windeployqt` để chép runtime cạnh executable khi công cụ này có sẵn.

```powershell
cd build
cmake -G "MinGW Makefiles" `
  -DCMAKE_PREFIX_PATH="E:/Qt/6.11.2/mingw_64" `
  -DCMAKE_C_COMPILER="E:/Qt/Tools/mingw1310_64/bin/gcc.exe" `
  -DCMAKE_CXX_COMPILER="E:/Qt/Tools/mingw1310_64/bin/g++.exe" `
  ..
cmake --build .
$env:PATH = "E:\Qt\6.11.2\mingw_64\bin;" + $env:PATH
.\bin\LibraryManagement.exe
```

Build tạo executable trong `build\bin`. Mọi thay đổi dữ liệu được ghi trực tiếp vào `data` ở thư mục gốc dự án nên vẫn còn sau khi xóa hoặc tạo lại thư mục build. CMake tự gọi `windeployqt` để đặt Qt runtime cạnh executable khi công cụ có trong Qt kit. Thư mục build được Git bỏ qua, nên người nhận mã nguồn có thể tạo build riêng bằng các lệnh trên.
