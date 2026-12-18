# The nasdaq simulator as an image: built from its own tree, in two stages.
#
# Built here rather than copied in: the image then holds exactly what the generator
# wrote, and a tree that does not compile cannot become an image that looks like it does.

FROM ubuntu:24.04 AS build

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        g++ cmake make libboost-program-options-dev ca-certificates \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . ./
COPY --from=protocols . /protocols/

RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release -DNASDAQ_PROTOCOLS=/protocols \
 && cmake --build /build --parallel

FROM ubuntu:24.04

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends libboost-program-options1.83.0 tzdata \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /venue
COPY --from=build /build/nasdaq_simulator ./

# The endpoints it serves on in a container, which is the one thing that differs from
# serving on a desktop: it listens on every interface rather than on loopback.
COPY docker/simulator.ini ./simulator.ini

RUN mkdir -p recordings

# Order entry.
EXPOSE 15011
EXPOSE 15012
EXPOSE 15013

# Its feeds are multicast, which a bridged network does not carry: a client on another
# machine shares this container's network.
# feed TotalView: 233.54.12.111:26477/udp

ENTRYPOINT ["./nasdaq_simulator"]
CMD ["--serve"]
