FROM gcc:13 AS build
WORKDIR /app

COPY . .

RUN apt-get update \
    && apt-get install -y --no-install-recommends libopencv-dev pkg-config \
    && rm -rf /var/lib/apt/lists/*

RUN g++ -o filter main.cpp gauss.cpp sobel.cpp `pkg-config --cflags --libs opencv4`
ENTRYPOINT ["/app/filter"]