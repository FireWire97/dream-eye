FROM debian:bullseye-slim

# Install required packages
RUN apt-get update && apt-get install -y \
    git \
    build-essential \
    cmake \
    ca-certificates \
    wget \
    file \
    binutils \
    && rm -rf /var/lib/apt/lists/*

# Clone Raspberry Pi tools (contains an armv6-targeting cross toolchain)
RUN git clone --depth 1 https://github.com/raspberrypi/tools.git /opt/rpi-tools \
    || (echo "Failed to clone raspberrypi/tools" && exit 1)

# Locate the prebuilt gcc toolchain inside the cloned repo and expose its
# bin directory at a stable location (/opt/rpi-toolchain-bin). This avoids
# shell glob expansion issues when setting ENV PATH.
RUN set -eux; \
    # Prefer the raspbian arm-rpi toolchain if present (older, known-good for armv6)
    TOOLCHAIN_DIR=$(ls -d /opt/rpi-tools/arm-bcm2708/arm-rpi-* 2>/dev/null | head -n1 || true); \
    if [ -n "$TOOLCHAIN_DIR" ]; then \
        echo "Found arm-rpi toolchain: $TOOLCHAIN_DIR"; \
        ln -s "$TOOLCHAIN_DIR/bin" /opt/rpi-toolchain-bin; \
    else \
        # Fallback to any gcc-linaro directory
        TOOLCHAIN_DIR=$(ls -d /opt/rpi-tools/arm-bcm2708/gcc-linaro* 2>/dev/null | head -n1 || true); \
        if [ -n "$TOOLCHAIN_DIR" ]; then \
            echo "Found gcc-linaro toolchain: $TOOLCHAIN_DIR"; \
            ln -s "$TOOLCHAIN_DIR/bin" /opt/rpi-toolchain-bin; \
        else \
            echo "No prebuilt toolchain found in /opt/rpi-tools/arm-bcm2708 - you may need to add one."; \
        fi; \
    fi; \
    ls -la /opt/rpi-tools || true; \
    ls -la /opt/rpi-toolchain-bin || true

# Add the canonical toolchain bin to PATH
ENV PATH=/opt/rpi-toolchain-bin:$PATH

# Set the working directory
WORKDIR /src

# Set default compiler
ENV CXX=arm-linux-gnueabihf-g++
ENV CC=arm-linux-gnueabihf-gcc