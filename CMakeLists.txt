cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt 6 path used by this machine; CMake can also find Qt from its environment.
set(QT_INSTALL_ROOT "E:/Qt/6.11.2/mingw_64")
if(EXISTS "${QT_INSTALL_ROOT}")
    list(PREPEND CMAKE_PREFIX_PATH "${QT_INSTALL_ROOT}")
endif()
find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(PROJECT_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_executable(LibraryManagement
    src/main.cpp
    src/models/Book.cpp src/models/Reader.cpp src/models/BorrowRecord.cpp src/models/Account.cpp
    src/controllers/AuthController.cpp src/controllers/BookController.cpp src/controllers/ReaderController.cpp src/controllers/BorrowController.cpp
    src/ds/LinkedList.cpp src/ds/CustomVector.cpp
    src/repository/CSVHandler.cpp
    src/services/AuthService.cpp src/services/BookService.cpp src/services/ReaderService.cpp src/services/BorrowService.cpp
    src/views/LoginDialog.cpp src/views/LoginDialog.h
    src/views/MainWindow.cpp src/views/MainWindow.h
    src/utils/FileHelper.cpp src/utils/IDGenerator.cpp src/utils/Validator.cpp
)
target_include_directories(LibraryManagement PRIVATE "${PROJECT_INCLUDE_DIR}")
target_link_libraries(LibraryManagement PRIVATE Qt6::Widgets)

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${QT_INSTALL_ROOT}/bin" "${Qt6_DIR}/../../../bin")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET LibraryManagement POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations "$<TARGET_FILE:LibraryManagement>"
            COMMENT "Deploying Qt runtime next to LibraryManagement.exe")
    endif()
endif()
