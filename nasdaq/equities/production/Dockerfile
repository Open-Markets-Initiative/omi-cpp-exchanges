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

# One binary per component of the distributed venue; distributed/compose.yaml runs one each.
COPY --from=build /build/nasdaq_distributed_gatewaymakerbasic ./
COPY --from=build /build/nasdaq_distributed_gatewaytakerbasic ./
COPY --from=build /build/nasdaq_distributed_gatewayreplay ./
COPY --from=build /build/nasdaq_distributed_gatewayrequests ./
COPY --from=build /build/nasdaq_distributed_gatewaymakersecond ./
COPY --from=build /build/nasdaq_distributed_gatewaytakersecond ./
COPY --from=build /build/nasdaq_distributed_gatewayfixmaker ./
COPY --from=build /build/nasdaq_distributed_gatewayfixtaker ./
COPY --from=build /build/nasdaq_distributed_gatewayfixmakerorders ./
COPY --from=build /build/nasdaq_distributed_gatewayfixtakerorders ./
COPY --from=build /build/nasdaq_distributed_boarda ./
COPY --from=build /build/nasdaq_distributed_boardb ./
COPY --from=build /build/nasdaq_distributed_outbound ./
COPY --from=build /build/nasdaq_distributed_sequencera ./
COPY --from=build /build/nasdaq_distributed_sequencerb ./
COPY --from=build /build/nasdaq_distributed_store ./
COPY --from=build /build/nasdaq_distributed_exchangestate ./
COPY --from=build /build/nasdaq_distributed_standbya ./
COPY --from=build /build/nasdaq_distributed_standbyb ./
COPY --from=build /build/nasdaq_distributed_operations ./
COPY --from=build /build/nasdaq_distributed_totalview ./
COPY --from=build /build/nasdaq_distributed_glimpse ./
COPY --from=build /build/nasdaq_distributed_totalviewtcp ./
COPY --from=build /build/nasdaq_distributed_totalviewrerequest ./
COPY --from=build /build/nasdaq_distributed_makerbasic ./
COPY --from=build /build/nasdaq_distributed_takerbasic ./
COPY --from=build /build/nasdaq_distributed_replay ./
COPY --from=build /build/nasdaq_distributed_requests ./
COPY --from=build /build/nasdaq_distributed_makersecond ./
COPY --from=build /build/nasdaq_distributed_takersecond ./
COPY --from=build /build/nasdaq_distributed_fixmaker ./
COPY --from=build /build/nasdaq_distributed_fixtaker ./

# The endpoints it serves on in a container, which is the one thing that differs from
# serving on a desktop: it listens on every interface rather than on loopback.
COPY docker/simulator.ini ./simulator.ini

RUN mkdir -p recordings

# Order entry, and the replay services a client logs in to.
EXPOSE 18111
EXPOSE 18112
EXPOSE 18113
EXPOSE 18114
EXPOSE 18115
EXPOSE 18116
EXPOSE 18119
EXPOSE 18120
# The Fix order entry
EXPOSE 18117
EXPOSE 18118
# Glimpse
EXPOSE 18102
# TotalViewTcp
EXPOSE 18103
# TotalViewRerequest
EXPOSE 18105/udp

# Its feeds are multicast, which a bridged network does not carry: a client on another
# machine takes the feed off a replay service above, or shares this container's network.
# feed TotalView A: 233.54.12.112:26479/udp
# feed TotalView B: 233.49.196.112:26480/udp

ENTRYPOINT ["./nasdaq_simulator"]
CMD ["--serve"]
