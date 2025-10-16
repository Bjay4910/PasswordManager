cmake_minimum_required(VERSION 3.16)
project(PasswordManager LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Helpful for IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# If Qt isn’t found automatically, uncomment and set your Qt path:
# set(CMAKE_PREFIX_PATH "/Users/kingjames/Qt/6.9.2/macos/lib/cmake")

# Let CMake run moc/uic/rcc automatically
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Qt packages we need
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

# Your sources (include the .ui!)
qt_add_executable(PasswordManager
    main.cpp
    mainwindow.cpp
    mainwindow.h

    credential.cpp
    credential.h
    databasemanager.cpp
    databasemanager.h
    userauthenticator.cpp
    userauthenticator.h
    utilities.cpp
    utilities.h
    mainwindow.ui
)

# Link Qt
target_link_libraries(PasswordManager PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql)

# So headers in this folder are found as "..."
target_include_directories(PasswordManager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# (Optional) make an .app bundle on macOS
if(APPLE)
  set_target_properties(PasswordManager PROPERTIES MACOSX_BUNDLE TRUE)
endif()
