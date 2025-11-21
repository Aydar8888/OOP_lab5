cmake_minimum_required(VERSION 3.14)
project(lab5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- GoogleTest ----
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.15.2
  TLS_VERIFY     false
)
FetchContent_MakeAvailable(googletest)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Создаем библиотеку с вашим пользовательским аллокатором
add_library(lab5_lib
    src/custom_memory_resource.cpp
)

# Основной исполняемый файл
add_executable(lab5
    main.cpp
)

# Связываем основной файл с вашей библиотекой
target_link_libraries(lab5 PRIVATE lab5_lib)

# Тестовый исполняемый файл
enable_testing()
add_executable(tests 
    test/tests_l5.cpp
)

# Связываем тесты с вашей библиотекой и GTest
target_link_libraries(tests PRIVATE GTest::gtest_main lab5_lib)

include(GoogleTest)
gtest_discover_tests(tests)