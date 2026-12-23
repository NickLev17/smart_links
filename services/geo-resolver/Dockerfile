FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ libgrpc++-dev libprotobuf-dev libabsl-dev \
    && rm -rf /var/lib/apt/lists/*
COPY services/geo-resolver/geo_resolver.cpp /src/geo_resolver.cpp
COPY proto /src/proto
WORKDIR /src
RUN g++ -std=c++17 -I/src geo_resolver.cpp /src/proto/geo.grpc.pb.cc /src/proto/geo.pb.cc -o geo-resolver -lgrpc++ -lgpr -labsl_synchronization -lprotobuf
CMD ["./geo-resolver"]