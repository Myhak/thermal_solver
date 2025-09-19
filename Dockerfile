# Dockerfile
FROM ubuntu:22.04

RUN apt update && apt install -y \
    build-essential \
    cmake \
    g++ \
    libomp-dev \
    git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt .
COPY main.cpp .
COPY src/ ./src/
COPY tests/ ./tests/

RUN mkdir -p build && \
    cd build && \
    cmake -DCMAKE_CXX_STANDARD=17 .. && \
    make -j$(nproc)

WORKDIR /app/build

CMD ["./thermal_solver"]