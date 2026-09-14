```text
LibraryManagement/
├── CMakeLists.txt (hoặc LibraryManagement.pro)
├── data/                           # Thư mục chứa các file dữ liệu .txt
│   ├── books.txt
│   ├── readers.txt
│   ├── borrows.txt
│   └── users.txt
│
├── include/                        # [TẤT CẢ FILE KHAI BÁO .h / .hpp]
│   ├── ds/                         # Cấu trúc dữ liệu tự cài đặt (Template Class)
│   │   ├── Node.h
│   │   ├── LinkedList.h            # Template class thường viết gộp .h & implementation
│   │   └── AVLTree.h
│   │
│   ├── models/                     # [Model Layer Headers]
│   │   ├── User.h
│   │   ├── Reader.h
│   │   ├── Book.h
│   │   └── BorrowRecord.h
│   │
│   ├── controllers/                # [Controller Layer Headers]
│   │   ├── AuthController.h
│   │   ├── BookController.h
│   │   ├── ReaderController.h
│   │   └── BorrowController.h
│   │
│   ├── views/                      # [View Layer Headers & UI]
│   │   ├── LoginWindow.h
│   │   ├── AdminDashboard.h
│   │   └── ReaderDashboard.h
│   │
│   └── utils/                      # [Utility Headers]
│       ├── FileHelper.h
│       ├── IDGenerator.h
│       └── Validator.h
│
├── src/                            # [TẤT CẢ FILE ĐỊNH NGHĨA .cpp]
│   ├── models/                     # [Model Implementation]
│   │   ├── User.cpp
│   │   ├── Reader.cpp
│   │   ├── Book.cpp
│   │   └── BorrowRecord.cpp
│   │
│   ├── controllers/                # [Controller Implementation]
│   │   ├── AuthController.cpp
│   │   ├── BookController.cpp
│   │   ├── ReaderController.cpp
│   │   └── BorrowController.cpp
│   │
│   ├── views/                      # [View Implementation]
│   │   ├── LoginWindow.cpp 
│   │   ├── AdminDashboard.cpp
│   │   ├── ReaderDashboard.cpp
│   │
│   ├── utils/                      # [Utility Implementation]
│   │   ├── FileHelper.cpp
│   │   ├── IDGenerator.cpp
│   │   └── Validator.cpp
│   │
│   └── main.cpp                    # Điểm khởi chạy ứng dụng
```