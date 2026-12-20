cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(LibraryManagement
    src/main.cpp
    src/models/Book.cpp src/models/Reader.cpp src/models/BorrowRecord.cpp src/models/Account.cpp
    src/controllers/AuthController.cpp src/controllers/BookController.cpp src/controllers/ReaderController.cpp src/controllers/BorrowController.cpp
    src/ds/LinkedList.cpp src/ds/CustomVector.cpp
    src/repository/CSVHandler.cpp
    src/services/AuthService.cpp src/services/BookService.cpp src/services/ReaderService.cpp src/services/BorrowService.cpp
    src/views/ConsoleUI.cpp
    src/utils/FileHelper.cpp src/utils/IDGenerator.cpp src/utils/Validator.cpp
)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/data")
configure_file(data/books.csv "${CMAKE_CURRENT_BINARY_DIR}/data/books.csv" COPYONLY)
configure_file(data/readers.csv "${CMAKE_CURRENT_BINARY_DIR}/data/readers.csv" COPYONLY)
configure_file(data/borrow_records.csv "${CMAKE_CURRENT_BINARY_DIR}/data/borrow_records.csv" COPYONLY)
configure_file(data/accounts.csv "${CMAKE_CURRENT_BINARY_DIR}/data/accounts.csv" COPYONLY)
