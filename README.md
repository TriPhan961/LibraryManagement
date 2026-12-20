# Hệ thống quản lý thư viện

Ứng dụng C++ giao diện dòng lệnh (console), không phụ thuộc Qt hay thư viện giao diện ngoài. Mã nguồn được chia thành models, controllers, services, repository, views, utils và danh sách liên kết tự cài đặt. Dữ liệu nằm trong bốn tệp CSV ở thư mục `data` cạnh chương trình.

## Chức năng

- Đăng nhập và phân quyền thủ thư / độc giả.
- Tra cứu sách; thủ thư thêm, sửa, ngừng lưu hành sách và quản lý độc giả.
- Lập phiếu mượn, trả sách, giới hạn 5 sách đang mượn và chặn mượn khi có sách quá hạn.
- Độc giả xem danh mục sách và phiếu mượn của mình; thủ thư xem thống kê tồn kho và quá hạn.
- Ghi CSV qua tệp tạm rồi thay tệp chính.

## Tài khoản mẫu

- Thủ thư: `admin` / `admin123`
- Độc giả: mã độc giả, ví dụ `RD001` / `reader123`

## Biên dịch và chạy

Cần CMake 3.16 trở lên và trình biên dịch hỗ trợ C++17.

```sh
cmake -S . -B build
cmake --build build
```

Chạy `build/LibraryManagement` (Windows: `build\Debug\LibraryManagement.exe` hoặc `build\LibraryManagement.exe`).
