cmake_minimum_required (VERSION 3.16)
project (QuadraticSolver LANGUAGES CXX)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Подключение Google Test через FetchContent ---
include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0   # Фиксируем стабильную версию
)
# Для Windows: предотвращаем переопределение настроек компилятора
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- Библиотека с реализацией ---
add_library(QuadraticSolver_lib src/QuadraticSolver.cpp)
target_include_directories(QuadraticSolver_lib PUBLIC src)

# --- Исполняемый файл с тестами ---
enable_testing()
add_executable(test_solver tests/test_solver.cpp)
target_link_libraries(test_solver PRIVATE QuadraticSolver_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_solver)