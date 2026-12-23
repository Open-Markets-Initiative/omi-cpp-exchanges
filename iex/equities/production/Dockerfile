# The iex simulator as an image: built from its own tree, in two stages.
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

RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release -DIEX_PROTOCOLS=/protocols \
 && cmake --build /build --parallel

FROM ubuntu:24.04

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends libboost-program-options1.83.0 tzdata \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /venue
COPY --from=build /build/iex_simulator ./

# One binary per component of the distributed venue; distributed/compose.yaml runs one each.
COPY --from=build /build/iex_distributed_gatewaymakerbasic ./
COPY --from=build /build/iex_distributed_gatewaytakerbasic ./
COPY --from=build /build/iex_distributed_engine ./
COPY --from=build /build/iex_distributed_sequencer ./
COPY --from=build /build/iex_distributed_store ./
COPY --from=build /build/iex_distributed_exchangestate ./
COPY --from=build /build/iex_distributed_operations ./
COPY --from=build /build/iex_distributed_listing ./
COPY --from=build /build/iex_distributed_tops ./
COPY --from=build /build/iex_distributed_deep ./
COPY --from=build /build/iex_distributed_deepplus ./
COPY --from=build /build/iex_distributed_topssnap ./
COPY --from=build /build/iex_distributed_deepsnap ./
COPY --from=build /build/iex_distributed_deepplussnap ./
COPY --from=build /build/iex_distributed_deepgapfill ./
COPY --from=build /build/iex_distributed_topsgapfill ./
COPY --from=build /build/iex_distributed_deepplusgapfill ./
COPY --from=build /build/iex_distributed_makerbasic ./
COPY --from=build /build/iex_distributed_takerbasic ./

# The endpoints it serves on in a container, which is the one thing that differs from
# serving on a desktop: it listens on every interface rather than on loopback.
COPY docker/simulator.ini ./simulator.ini

RUN mkdir -p recordings

# Order entry, and the replay services a client asks.
EXPOSE 9211
EXPOSE 9212
# DeepSnap
EXPOSE 11579
# TopsSnap
EXPOSE 11580
# DeepPlusSnap
EXPOSE 11581
# DeepGapFill
EXPOSE 11582
# TopsGapFill
EXPOSE 11583
# DeepPlusGapFill
EXPOSE 11584

# Its feeds are multicast, which a bridged network does not carry: a client on another
# machine takes the feed off a replay service above, or shares this container's network.
# feed Tops A: 233.54.12.21:10201/udp
# feed Tops B: 233.54.12.31:10211/udp
# feed Deep A: 233.54.12.22:10202/udp
# feed Deep B: 233.54.12.32:10212/udp
# feed DeepPlus A: 233.54.12.23:10203/udp
# feed DeepPlus B: 233.54.12.33:10213/udp

ENTRYPOINT ["./iex_simulator"]
CMD ["--serve"]
