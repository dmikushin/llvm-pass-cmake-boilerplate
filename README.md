# LLVM Pass CMake Boilerplate

A universal CMake-based template for developing, testing, and demonstrating custom LLVM passes. This project provides a ready-to-use build system that requires minimal configuration to prototype new LLVM passes.

## Project Structure

```
├── CMakeLists.txt          # Main CMake configuration
├── src/                    # Source files
│   ├── *_pass.cpp         # LLVM pass implementation
│   ├── *_pass_version.cpp # Version utility for dependency tracking
│   └── *.cpp              # C/C++ API implementation
├── include/               # Public headers
├── test/                  # Unit tests with GoogleTest
├── example/               # Usage examples
└── ThirdParty/           # External dependencies (GoogleTest)
```

## CMake Architecture

This template implements a sophisticated CMake architecture that provides seamless integration of LLVM passes with consumer code through target dependencies and interface propagation.

### Core Components

#### 1. LLVM Pass Library (`${PROJECT_NAME}_pass`)

The LLVM pass is built as a shared library:

```cmake
add_library(${PROJECT_NAME}_pass SHARED src/${PROJECT_NAME}_pass.cpp)
target_include_directories(${PROJECT_NAME}_pass PRIVATE ${LLVM_INCLUDE_DIRS})
target_compile_definitions(${PROJECT_NAME}_pass PRIVATE ${LLVM_DEFINITIONS})
llvm_config(${PROJECT_NAME}_pass USE_SHARED support core irreader)
```

This creates the actual pass plugin that LLVM will load.

#### 2. Version Tracking System

A unique dependency tracking mechanism ensures tests and examples are recompiled when the pass changes:

```cmake
# Build executable that generates version header
add_executable(${PROJECT_NAME}_pass_version src/${PROJECT_NAME}_pass_version.cpp)
target_link_libraries(${PROJECT_NAME}_pass_version ${PROJECT_NAME}_pass)

# Generate header with version information
add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_pass_version.h
    COMMAND ${PROJECT_NAME}_pass_version > ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_pass_version.h
    DEPENDS ${PROJECT_NAME}_pass_version
    COMMENT "Generating ${PROJECT_NAME}_version.h"
)
```

#### 3. C/C++ API Library (`${PROJECT_NAME}_api`)

Provides runtime API for applications:

```cmake
add_library(${PROJECT_NAME}_api SHARED "src/*.cpp" ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_pass_version.h)
target_include_directories(${PROJECT_NAME}_api PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
```

#### 4. Interface Target with Automatic Pass Integration

The key innovation is an interface target that automatically adds the pass plugin to compilation flags:

```cmake
add_library(${PROJECT_NAME} INTERFACE)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
target_compile_options(${PROJECT_NAME} INTERFACE -fpass-plugin=$<TARGET_FILE:${PROJECT_NAME}_pass>)
target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${PROJECT_NAME} INTERFACE ${PROJECT_NAME}_api)
```

### How It Works

1. **Pass Compilation**: The LLVM pass is compiled as a shared library plugin
2. **Interface Propagation**: When a target links to `${PROJECT_NAME}`, it automatically receives:
   - The `-fpass-plugin=<path-to-pass>` compiler flag via `target_compile_options(INTERFACE)`
   - Include directories for the public API
   - Runtime library linkage
3. **Automatic Discovery**: CMake's generator expressions (`$<TARGET_FILE:...>`) resolve the actual path to the compiled pass
4. **Dependency Tracking**: The version header system ensures proper rebuilds when the pass changes

### Consumer Usage

Tests and examples simply link to the interface target:

```cmake
# In test/CMakeLists.txt
add_executable(${PROJECT_NAME}_test ${PROJECT_NAME}_test.cpp)
target_link_libraries(${PROJECT_NAME}_test ${PROJECT_NAME} gtest)

# In example/CMakeLists.txt
add_executable(${PROJECT_NAME}_example ${PROJECT_NAME}_example.c)
target_link_libraries(${PROJECT_NAME}_example ${PROJECT_NAME})
```

The pass is automatically applied during compilation without any manual flag management.

## Requirements

- **Clang Compiler**: Both C and C++ compilers must be Clang (same version)
- **LLVM Development Libraries**: Matching the Clang version
- **CMake 3.10+**

The build system automatically:
- Detects the Clang version
- Finds the corresponding LLVM installation
- Configures all necessary compiler flags and include paths

## Build Instructions

### Recommended: Using CMake Presets (CMake 3.19+)

The project includes `CMakePresets.json` with preconfigured settings for Clang 19:

```bash
# Configure with preset (automatically uses clang-19/clang++-19)
cmake --preset default

# Build
cmake --build --preset default

# Run tests
ctest --preset default
```

### Alternative: Manual Configuration

If you prefer manual compiler selection or use a different Clang version:

```bash
mkdir build && cd build
CC=clang-19 CXX=clang++-19 cmake ..
make
make test
```

## Key Features

- **Zero Configuration**: Works out-of-the-box for most LLVM pass development scenarios
- **CMake Presets**: Preconfigured build settings with automatic compiler selection
- **Automatic Dependency Management**: Pass flags are automatically propagated to consumers
- **Cross-Platform**: Supports Windows, macOS, and Linux
- **Integrated Testing**: GoogleTest integration with automatic pass application
- **Version Synchronization**: Automatic rebuild detection when pass changes
- **Modular Design**: Clear separation between pass implementation, API, and usage examples

## Extending the Template

To create a new pass:

1. Replace the pass implementation in `src/`
2. Update the public API in `include/` and `src/`
3. Modify tests in `test/`
4. Update examples in `example/`

The CMake infrastructure remains unchanged, providing a stable foundation for rapid prototyping of new LLVM passes.