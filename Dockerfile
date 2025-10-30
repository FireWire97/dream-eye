FROM debian:bullseye-slim

SHELL ["/bin/bash", "-c"]

# Install all required packages in one layer
RUN apt-get update && apt-get install -y \
    bash \
    git \
    build-essential \
    cmake \
    ca-certificates \
    wget \
    file \
    binutils \
    pkg-config \
    make \
    crossbuild-essential-armhf \
    unzip \
    # image must have static dev libs available for static OpenCV build
    zlib1g-dev \
    libjpeg-dev \
    libpng-dev \
    libtiff-dev \
    libavcodec-dev \
    libavformat-dev \
    libswscale-dev \
    libv4l-dev \
    && rm -rf /var/lib/apt/lists/*

# Set up Raspberry Pi cross-compilation toolchain
RUN git clone --depth 1 https://github.com/raspberrypi/tools.git /opt/rpi-tools && \
    TOOLCHAIN_DIR=$(ls -d /opt/rpi-tools/arm-bcm2708/arm-rpi-* 2>/dev/null | head -n1) && \
    if [ -n "$TOOLCHAIN_DIR" ]; then \
        echo "Found arm-rpi toolchain: $TOOLCHAIN_DIR" && \
        ln -s "$TOOLCHAIN_DIR/bin" /opt/rpi-toolchain-bin; \
    else \
        echo "No prebuilt toolchain found in /opt/rpi-tools/arm-bcm2708 - failing." && \
        exit 1; \
    fi

# Copy the toolchain file
COPY arm-linux-gnueabihf.cmake /opt/arm-linux-gnueabihf.cmake

# Install OpenCV for ARM
RUN mkdir -p /opt/opencv-install && \
    mkdir -p /opt/opencv && cd /opt/opencv && \
    wget -q https://github.com/opencv/opencv/archive/4.8.0.zip && \
    unzip 4.8.0.zip && \
    rm 4.8.0.zip && \
    cd opencv-4.8.0 && \
    mkdir build && cd build && \
    cmake \
    -DCMAKE_TOOLCHAIN_FILE=/opt/arm-linux-gnueabihf.cmake \
    -DCMAKE_INSTALL_PREFIX=/usr/local \
    -DCMAKE_PREFIX_PATH=/opt/opencv-install/usr/local \
    -DOpenCV_DIR=/opt/opencv-install/usr/local/lib/cmake/opencv4 \
    -S .. \
    -DCMAKE_BUILD_TYPE=RELEASE \
    -DCMAKE_INSTALL_PREFIX=/usr/local \
    -DENABLE_NEON=OFF \
    -DENABLE_VFPV3=OFF \
    -DBUILD_TESTS=OFF \
    -DBUILD_PERF_TESTS=OFF \
    -DBUILD_EXAMPLES=OFF \
    -DBUILD_opencv_python3=OFF \
    -DBUILD_opencv_python2=OFF \
    -DWITH_CUDA=OFF \
    -DWITH_OPENCL=OFF \
    -DWITH_GTK=OFF \
    -DWITH_IPP=OFF \
    -DWITH_FFMPEG=OFF \
    -DWITH_GSTREAMER=OFF \
    -DWITH_V4L=OFF \
    -DWITH_LIBV4L=OFF \
    -DWITH_PROTOBUF=OFF \
    -DBUILD_PROTOBUF=OFF \
    -DWITH_WEBP=OFF \
    -DWITH_TIFF=OFF \
    -DWITH_1394=OFF \
    -DWITH_HDR=OFF \
    -DWITH_QUIRC=OFF \
    -DBUILD_opencv_apps=OFF \
    -DBUILD_opencv_dnn=OFF \
    -DBUILD_opencv_ml=OFF \
    -DBUILD_opencv_video=OFF \
    -DBUILD_opencv_features2d=OFF \
    -DBUILD_opencv_calib3d=OFF \
    -DBUILD_opencv_objdetect=OFF \
    -DBUILD_opencv_photo=OFF \
    -DBUILD_opencv_highgui=OFF \
    -DBUILD_opencv_videoio=OFF \
    -DBUILD_opencv_flann=OFF \
    -DBUILD_opencv_gapi=OFF \
    -DBUILD_opencv_stitching=OFF \
    -DBUILD_LIST=core,imgproc,imgcodecs \
    -DBUILD_SHARED_LIBS=OFF \
    -DWITH_ADE=OFF \
    -DWITH_GAPI=OFF \
    -DBUILD_ZLIB=ON \
    -DBUILD_JPEG=ON \
    -DBUILD_PNG=ON \
    -DWITH_JPEG=ON \
    -DWITH_PNG=ON \
    -DWITH_ZLIB=ON \
    -DPROTOBUF_UPDATE_FILES=OFF \
    -DCMAKE_CXX_FLAGS="-fPIC" \
    -DCMAKE_C_FLAGS="-fPIC" && \
        make -j$(nproc) \
        && make install \
    && cd / \
    && rm -rf /opt/opencv

# Add the canonical toolchain bin and system paths
ENV PATH="/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/opt/rpi-toolchain-bin"

# Set the working directory
WORKDIR /src

# Set default compiler and paths
ENV CXX=arm-linux-gnueabihf-g++
ENV CC=arm-linux-gnueabihf-gcc
ENV PKG_CONFIG_PATH=/usr/local/lib/pkgconfig
ENV LD_LIBRARY_PATH=/usr/local/lib