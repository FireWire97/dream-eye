set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Specify the cross compiler
set(CMAKE_C_COMPILER /opt/rpi-toolchain-bin/arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER /opt/rpi-toolchain-bin/arm-linux-gnueabihf-g++)

# Set the target environment paths
set(CMAKE_FIND_ROOT_PATH 
	/opt/rpi-toolchain-bin/../arm-linux-gnueabihf
	/usr/local
)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
set(OpenCV_DIR /usr/local/lib/cmake/opencv4)

# Set compilation flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mcpu=arm1176jzf-s -mfpu=vfp -mfloat-abi=hard -marm -mno-thumb-interwork")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mcpu=arm1176jzf-s -mfpu=vfp -mfloat-abi=hard -marm -mno-thumb-interwork -D_GLIBCXX_USE_CXX11_ABI=0")