cmake_minimum_required(VERSION 3.10)

project(llvm_cmake LANGUAGES C CXX)

# Require that the used C and C++ compilers are the save version of Clang.
if(NOT "${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
    message(FATAL_ERROR "C++ compiler must be Clang")
endif()
if(NOT "${CMAKE_C_COMPILER_ID}" STREQUAL "Clang")
    message(FATAL_ERROR "C compiler must be Clang")
endif()
if(NOT "${CMAKE_C_COMPILER_VERSION}" STREQUAL "${CMAKE_CXX_COMPILER_VERSION}")
    message(FATAL_ERROR "C and C++ compiler versions must be the same")
endif()

if(WIN32)
    set(DISABLE_RTTI_FLAG /GR-)
elseif(APPLE OR UNIX)
    set(DISABLE_RTTI_FLAG -fno-rtti)
else()
    message(FATAL_ERROR "Operating system not supported")
endif()

string(REGEX MATCH "^([0-9]+)" CXX_COMPILER_VERSION_MAJOR ${CMAKE_CXX_COMPILER_VERSION})

# Find the LLVM package of the same version as the used Clang compiler
find_package(LLVM CONFIG REQUIRED PATHS "/usr/lib/llvm-${CXX_COMPILER_VERSION_MAJOR}/lib/cmake" NO_DEFAULT_PATH)

add_subdirectory(ThirdParty/googletest EXCLUDE_FROM_ALL)

# Set the LLVM directory
list(APPEND CMAKE_PREFIX_PATH "${LLVM_DIR}")

# LLVM pass target
add_library(${PROJECT_NAME}_pass SHARED src/${PROJECT_NAME}_pass.cpp)
target_include_directories(${PROJECT_NAME}_pass PRIVATE ${LLVM_INCLUDE_DIRS})
target_compile_definitions(${PROJECT_NAME}_pass PRIVATE ${LLVM_DEFINITIONS})
# Use DWARF 4 for Valgrind compatibility: https://github.com/llvm/llvm-project/issues/56550
target_compile_options(${PROJECT_NAME}_pass PRIVATE -gdwarf-4)
llvm_config(${PROJECT_NAME}_pass USE_SHARED support core irreader)
set_target_properties(${PROJECT_NAME}_pass PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

# Build an executable, which generates a header to use an artificial dependency
# between the LLVM pass library and the testing programs. By including this header
# in the test programs, we ensure that they are always recompiled whenever the
# LLVM pass library is rebuilt.
add_executable(${PROJECT_NAME}_pass_version src/${PROJECT_NAME}_pass_version.cpp)
target_link_libraries(${PROJECT_NAME}_pass_version ${PROJECT_NAME}_pass)

# Add a custom command to generate the version header
add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_pass_version.h
    COMMAND ${PROJECT_NAME}_pass_version > ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_pass_version.h
    DEPENDS ${PROJECT_NAME}_pass_version
    COMMENT "Generating ${PROJECT_NAME}_version.h"
)

# Build C/C++ API library
add_library(${PROJECT_NAME}_api SHARED "src/${PROJECT_NAME}.cpp" ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_pass_version.h)
target_include_directories(${PROJECT_NAME}_api PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(${PROJECT_NAME}_api PUBLIC ${CMAKE_CURRENT_BINARY_DIR})

# Build an ad-hoc library, which shall add our LLVM pass to the command line
# of the target project.
add_library(${PROJECT_NAME} INTERFACE)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
target_compile_options(${PROJECT_NAME} INTERFACE -fpass-plugin=$<TARGET_FILE:${PROJECT_NAME}_pass>)
target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${PROJECT_NAME} INTERFACE ${PROJECT_NAME}_api)

enable_testing()
add_subdirectory(test)
add_subdirectory(example)

