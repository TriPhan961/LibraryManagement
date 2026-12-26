# Hệ thống Quản lý Thư viện

## 1. Giới thiệu dự án

Ứng dụng quản lý thư viện được viết bằng ngôn ngữ lập trình C++ và thư viện đồ họa Qt. Chương trình hỗ trợ phân quyền thủ thư và độc giả, quản lý sách cùng nghiệp vụ mượn/trả. 

## 2. Chức năng chính

### Thủ thư

- Đăng nhập và đăng xuất.
- Tra cứu sách theo tên sách, tác giả hoặc thể loại.
- Thêm, cập nhật và ngừng lưu hành sách.
- Tạo, cập nhật thông tin và khóa tài khoản độc giả.
- Lập phiếu mượn, ghi nhận trả sách.
- Đổi hạn trả cho một phiếu hoặc áp dụng cho tất cả phiếu đang mượn.
- Xem thống kê số đầu sách hoạt động, số bản còn, phiếu đang mượn và phiếu quá hạn.

### Độc giả

- Đăng nhập và đăng xuất.
- Tra cứu sách theo tên sách, tác giả hoặc thể loại.
- Xem các phiếu mượn gắn với tài khoản của mình.
- Xem thông tin tổng quan về sách và phiếu mượn.

## 3. Cấu trúc thư mục

```text
ProjectPFIEV_LibraryManagement/
├── CMakeLists.txt             # Cấu hình biên dịch CMake và Qt 6
├── README.md
├── data/                      # Dữ liệu CSV của ứng dụng
│   ├── accounts.csv
│   ├── books.csv
│   ├── borrow_records.csv
│   └── readers.csv
├── src/
│   ├── main.cpp               # Khởi tạo ứng dụng, đăng nhập và phiên làm việc
│   ├── controllers/           # Điều phối thao tác và kiểm tra quyền
│   ├── ds/                    # Cấu trúc dữ liệu tự cài đặt
│   ├── models/                # Các lớp dữ liệu sách, độc giả, phiếu mượn, tài khoản
│   ├── repository/            # Đọc và ghi dữ liệu CSV
│   ├── services/              # Xử lý nghiệp vụ
│   ├── utils/                 # Tiện ích, kiểm tra dữ liệu và sinh mã
│   └── views/                 # Giao diện Qt: đăng nhập và cửa sổ chính
└── 
```

## 4. Cách chạy chương trình

### Biên dịch và chạy trên Windows

Cài đặt CMake, Qt 6 (module Widgets) và MinGW tương thích với bộ Qt. Các đường dẫn dưới đây khớp với cấu hình CMake hiện tại của dự án; nếu Qt hoặc MinGW được cài ở vị trí khác, hãy thay các đường dẫn tương ứng.

Mở PowerShell tại thư mục gốc dự án, sau đó chạy:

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

Thay các đường dẫn trên bằng đường dẫn tương ứng trong thư mục Qt của bạn.

CMake đặt chương trình tại `build\bin\LibraryManagement.exe` và tự chạy `windeployqt` sau khi biên dịch nếu công cụ này có trong bộ Qt. Ứng dụng đọc và ghi dữ liệu ở thư mục `data` tại thư mục gốc dự án.

