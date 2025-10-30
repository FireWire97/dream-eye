cmake_minimum_required(VERSION 3.10)
project(dream-eye)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_definitions(-D_GLIBCXX_USE_CXX11_ABI=0)

## Set OpenCV paths (installed to /usr/local inside the image)
set(OpenCV_DIR /usr/local/lib/cmake/opencv4)
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} /usr/local)

# Set cross-compilation flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mcpu=arm1176jzf-s -mfpu=vfp -mfloat-abi=hard -marm -mno-thumb-interwork")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mcpu=arm1176jzf-s -mfpu=vfp -mfloat-abi=hard -marm -mno-thumb-interwork")

# Enable static linking
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")
set(BUILD_SHARED_LIBS OFF)
set(OpenCV_STATIC ON)
set(OpenCV_SHARED OFF)

# Find OpenCV package
find_package(OpenCV 4.8.0 EXACT REQUIRED PATHS /usr/local NO_DEFAULT_PATH)

# Add executable
add_executable(dream-eye main.cpp)

# Link OpenCV libraries and other required libraries
target_link_libraries(dream-eye 
    -Wl,-Bstatic ${OpenCV_LIBS} -Wl,-Bdynamic
    pthread
    dl
    rt
)