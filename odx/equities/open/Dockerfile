# The odx simulator as an image: built from its own tree, in two stages.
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

RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release -DODX_PROTOCOLS=/protocols \
 && cmake --build /build --parallel

FROM ubuntu:24.04

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends libboost-program-options1.83.0 tzdata \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /venue
COPY --from=build /build/odx_simulator ./

# One binary per component of the distributed venue; distributed/compose.yaml runs one each.
COPY --from=build /build/odx_distributed_gatewaymakerbasic ./
COPY --from=build /build/odx_distributed_gatewaytakerbasic ./
COPY --from=build /build/odx_distributed_gatewayreplay ./
COPY --from=build /build/odx_distributed_engine ./
COPY --from=build /build/odx_distributed_sequencer ./
COPY --from=build /build/odx_distributed_scheduler ./
COPY --from=build /build/odx_distributed_itch ./
COPY --from=build /build/odx_distributed_glimpse ./
COPY --from=build /build/odx_distributed_itchtcp ./
COPY --from=build /build/odx_distributed_makerbasic ./
COPY --from=build /build/odx_distributed_takerbasic ./
COPY --from=build /build/odx_distributed_replay ./

# The endpoints it serves on in a container, which is the one thing that differs from
# serving on a desktop: it listens on every interface rather than on loopback.
COPY docker/simulator.ini ./simulator.ini

RUN mkdir -p recordings

# Order entry, and the replay services a client logs in to.
EXPOSE 16011
EXPOSE 16012
EXPOSE 16013
# Glimpse
EXPOSE 16002
# ItchTcp
EXPOSE 16003

# Its feeds are multicast, which a bridged network does not carry: a client on another
# machine takes the feed off a replay service above, or shares this container's network.
# feed Itch: 233.54.12.121:26501/udp

ENTRYPOINT ["./odx_simulator"]
CMD ["--serve"]
