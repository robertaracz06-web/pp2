cmake_minimum_required(VERSION 3.10)
project(CatalogOnline)

# Setăm standardul C++ la C++17 pentru a putea folosi funcționalități moderne
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 1. Creăm o "bibliotecă" comună din fișierele din folderul shared
add_library(shared_lib 
    shared/classes/Data.cpp 
    shared/classes/Elev.cpp 
    shared/classes/Nota.cpp 
    shared/classes/Absenta.cpp
)

# Spunem compilatorului unde să găsească fișierele .hpp (headerele)
target_include_directories(shared_lib PUBLIC shared/classes)

# 2. Creăm executabilul pentru app1 (Student 1)
add_executable(app_1 app1.cpp)
target_link_libraries(app_1 shared_lib)

# 3. Creăm executabilul pentru app2 (Student 2)
add_executable(app_2 app2.cpp)
target_link_libraries(app_2 shared_lib)