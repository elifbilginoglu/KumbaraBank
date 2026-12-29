cmake_minimum_required(VERSION 3.20)
project(kumbarabank VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
    src/kumbarabank.cpp
    src/Para.cpp
    src/Tarih.cpp
    src/Islem.cpp
    src/BankaHatalari.cpp
    src/Hesap.cpp
    src/VadesizHesap.cpp
    src/VadeliHesap.cpp
    src/KrediKartiHesabi.cpp
    src/Musteri.cpp
    src/Banka.cpp
    src/DosyaDeposu.cpp
)
target_include_directories(cekirdek PUBLIC include)

if(MSVC)
    target_compile_options(cekirdek PUBLIC /W4)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
