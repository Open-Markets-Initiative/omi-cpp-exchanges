# The cme simulator as an image: built from its own tree, in two stages.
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

RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release -DCME_PROTOCOLS=/protocols \
 && cmake --build /build --parallel

FROM ubuntu:24.04

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends libboost-program-options1.83.0 tzdata \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /venue
COPY --from=build /build/cme_simulator ./

# One binary per component of the distributed venue; distributed/compose.yaml runs one each.
COPY --from=build /build/cme_distributed_gateway64 ./
COPY --from=build /build/cme_distributed_gateway54 ./
COPY --from=build /build/cme_distributed_gateway50 ./
COPY --from=build /build/cme_distributed_gateway82 ./
COPY --from=build /build/cme_distributed_gateway52 ./
COPY --from=build /build/cme_distributed_gateway56 ./
COPY --from=build /build/cme_distributed_gateway58 ./
COPY --from=build /build/cme_distributed_gateway60 ./
COPY --from=build /build/cme_distributed_gateway61 ./
COPY --from=build /build/cme_distributed_gateway62 ./
COPY --from=build /build/cme_distributed_gateway68 ./
COPY --from=build /build/cme_distributed_gateway70 ./
COPY --from=build /build/cme_distributed_gateway71 ./
COPY --from=build /build/cme_distributed_gateway72 ./
COPY --from=build /build/cme_distributed_gateway74 ./
COPY --from=build /build/cme_distributed_gateway76 ./
COPY --from=build /build/cme_distributed_gateway78 ./
COPY --from=build /build/cme_distributed_gateway80 ./
COPY --from=build /build/cme_distributed_gateway84 ./
COPY --from=build /build/cme_distributed_gateway88 ./
COPY --from=build /build/cme_distributed_gateway90 ./
COPY --from=build /build/cme_distributed_gatewayconvenience ./
COPY --from=build /build/cme_distributed_board64 ./
COPY --from=build /build/cme_distributed_sequencer64 ./
COPY --from=build /build/cme_distributed_board54 ./
COPY --from=build /build/cme_distributed_sequencer54 ./
COPY --from=build /build/cme_distributed_board50 ./
COPY --from=build /build/cme_distributed_sequencer50 ./
COPY --from=build /build/cme_distributed_board82 ./
COPY --from=build /build/cme_distributed_sequencer82 ./
COPY --from=build /build/cme_distributed_board52 ./
COPY --from=build /build/cme_distributed_sequencer52 ./
COPY --from=build /build/cme_distributed_board56 ./
COPY --from=build /build/cme_distributed_sequencer56 ./
COPY --from=build /build/cme_distributed_board58 ./
COPY --from=build /build/cme_distributed_sequencer58 ./
COPY --from=build /build/cme_distributed_board60 ./
COPY --from=build /build/cme_distributed_sequencer60 ./
COPY --from=build /build/cme_distributed_board61 ./
COPY --from=build /build/cme_distributed_sequencer61 ./
COPY --from=build /build/cme_distributed_board62 ./
COPY --from=build /build/cme_distributed_sequencer62 ./
COPY --from=build /build/cme_distributed_board68 ./
COPY --from=build /build/cme_distributed_sequencer68 ./
COPY --from=build /build/cme_distributed_board70 ./
COPY --from=build /build/cme_distributed_sequencer70 ./
COPY --from=build /build/cme_distributed_board71 ./
COPY --from=build /build/cme_distributed_sequencer71 ./
COPY --from=build /build/cme_distributed_board72 ./
COPY --from=build /build/cme_distributed_sequencer72 ./
COPY --from=build /build/cme_distributed_board74 ./
COPY --from=build /build/cme_distributed_sequencer74 ./
COPY --from=build /build/cme_distributed_board76 ./
COPY --from=build /build/cme_distributed_sequencer76 ./
COPY --from=build /build/cme_distributed_board78 ./
COPY --from=build /build/cme_distributed_sequencer78 ./
COPY --from=build /build/cme_distributed_board80 ./
COPY --from=build /build/cme_distributed_sequencer80 ./
COPY --from=build /build/cme_distributed_board84 ./
COPY --from=build /build/cme_distributed_sequencer84 ./
COPY --from=build /build/cme_distributed_board88 ./
COPY --from=build /build/cme_distributed_sequencer88 ./
COPY --from=build /build/cme_distributed_board90 ./
COPY --from=build /build/cme_distributed_sequencer90 ./
COPY --from=build /build/cme_distributed_equity ./
COPY --from=build /build/cme_distributed_equityoptions ./
COPY --from=build /build/cme_distributed_rates ./
COPY --from=build /build/cme_distributed_rateoptions ./
COPY --from=build /build/cme_distributed_fxfutures ./
COPY --from=build /build/cme_distributed_commodityfutures ./
COPY --from=build /build/cme_distributed_equityfutures318 ./
COPY --from=build /build/cme_distributed_equityoptions319 ./
COPY --from=build /build/cme_distributed_fxoptions ./
COPY --from=build /build/cme_distributed_channel324 ./
COPY --from=build /build/cme_distributed_eventbasedcontracts ./
COPY --from=build /build/cme_distributed_eventcontractsii ./
COPY --from=build /build/cme_distributed_cbotcommodityfutures ./
COPY --from=build /build/cme_distributed_cbotcommodityoptions ./
COPY --from=build /build/cme_distributed_cbotinterestratefutures ./
COPY --from=build /build/cme_distributed_cbotinterestrateoptions ./
COPY --from=build /build/cme_distributed_cbotinterestratefuturesii ./
COPY --from=build /build/cme_distributed_channel352 ./
COPY --from=build /build/cme_distributed_channel353 ./
COPY --from=build /build/cme_distributed_comexoptions ./
COPY --from=build /build/cme_distributed_nymexcrudeandcruderefinedfutures ./
COPY --from=build /build/cme_distributed_nymexcrudeandcruderefinedoptions ./
COPY --from=build /build/cme_distributed_nymexnatgasandothernoncrudeenergyfutures ./
COPY --from=build /build/cme_distributed_bmdfutures ./
COPY --from=build /build/cme_distributed_makerbasic64 ./
COPY --from=build /build/cme_distributed_takerbasic64 ./
COPY --from=build /build/cme_distributed_makerbasic54 ./
COPY --from=build /build/cme_distributed_takerbasic54 ./
COPY --from=build /build/cme_distributed_makerbasic50 ./
COPY --from=build /build/cme_distributed_takerbasic50 ./
COPY --from=build /build/cme_distributed_makerbasic82 ./
COPY --from=build /build/cme_distributed_takerbasic82 ./
COPY --from=build /build/cme_distributed_makerbasic52 ./
COPY --from=build /build/cme_distributed_takerbasic52 ./
COPY --from=build /build/cme_distributed_makerbasic56 ./
COPY --from=build /build/cme_distributed_takerbasic56 ./
COPY --from=build /build/cme_distributed_makerbasic58 ./
COPY --from=build /build/cme_distributed_takerbasic58 ./
COPY --from=build /build/cme_distributed_makerbasic60 ./
COPY --from=build /build/cme_distributed_takerbasic60 ./
COPY --from=build /build/cme_distributed_makerbasic61 ./
COPY --from=build /build/cme_distributed_takerbasic61 ./
COPY --from=build /build/cme_distributed_makerbasic62 ./
COPY --from=build /build/cme_distributed_takerbasic62 ./
COPY --from=build /build/cme_distributed_makerbasic68 ./
COPY --from=build /build/cme_distributed_takerbasic68 ./
COPY --from=build /build/cme_distributed_makerbasic70 ./
COPY --from=build /build/cme_distributed_takerbasic70 ./
COPY --from=build /build/cme_distributed_makerbasic71 ./
COPY --from=build /build/cme_distributed_takerbasic71 ./
COPY --from=build /build/cme_distributed_makerbasic72 ./
COPY --from=build /build/cme_distributed_takerbasic72 ./
COPY --from=build /build/cme_distributed_makerbasic74 ./
COPY --from=build /build/cme_distributed_takerbasic74 ./
COPY --from=build /build/cme_distributed_makerbasic76 ./
COPY --from=build /build/cme_distributed_takerbasic76 ./
COPY --from=build /build/cme_distributed_makerbasic78 ./
COPY --from=build /build/cme_distributed_takerbasic78 ./
COPY --from=build /build/cme_distributed_makerbasic80 ./
COPY --from=build /build/cme_distributed_takerbasic80 ./
COPY --from=build /build/cme_distributed_makerbasic84 ./
COPY --from=build /build/cme_distributed_takerbasic84 ./
COPY --from=build /build/cme_distributed_makerbasic88 ./
COPY --from=build /build/cme_distributed_takerbasic88 ./
COPY --from=build /build/cme_distributed_makerbasic90 ./
COPY --from=build /build/cme_distributed_takerbasic90 ./

# The endpoints it serves on in a container, which is the one thing that differs from
# serving on a desktop: it listens on every interface rather than on loopback.
COPY docker/simulator.ini ./simulator.ini

RUN mkdir -p recordings

# Order entry.
EXPOSE 11010
EXPOSE 11011
EXPOSE 11012
EXPOSE 11013
EXPOSE 11014
EXPOSE 11015
EXPOSE 11016
EXPOSE 11017
EXPOSE 11018
EXPOSE 11019
EXPOSE 11020
EXPOSE 11021
EXPOSE 11022
EXPOSE 11023
EXPOSE 11024
EXPOSE 11025
EXPOSE 11026
EXPOSE 11027
EXPOSE 11028
EXPOSE 11029
EXPOSE 11030
EXPOSE 11031

# Its feeds are multicast, which a bridged network does not carry: a client on another
# machine shares this container's network.
# feed Equity: 239.255.31.10:14310/udp
# feed EquityOptions: 239.255.31.11:14311/udp
# feed Rates: 239.255.31.12:14312/udp
# feed RateOptions: 239.255.31.13:14313/udp
# feed FxFutures: 239.255.31.14:14314/udp
# feed CommodityFutures: 239.255.31.16:14316/udp
# feed EquityFutures318: 239.255.31.18:14318/udp
# feed EquityOptions319: 239.255.31.19:14319/udp
# feed FxOptions: 239.255.31.21:14321/udp
# feed Channel324: 239.255.31.24:14324/udp
# feed EventBasedContracts: 239.255.31.29:14329/udp
# feed EventContractsIi: 239.255.31.33:14333/udp
# feed CbotCommodityFutures: 239.255.31.40:14340/udp
# feed CbotCommodityOptions: 239.255.31.41:14341/udp
# feed CbotInterestRateFutures: 239.255.31.44:14344/udp
# feed CbotInterestRateOptions: 239.255.31.45:14345/udp
# feed CbotInterestRateFuturesIi: 239.255.31.48:14348/udp
# feed Channel352: 239.255.31.52:14352/udp
# feed Channel353: 239.255.31.53:14353/udp
# feed ComexOptions: 239.255.31.61:14361/udp
# feed NymexCrudeAndCrudeRefinedFutures: 239.255.31.82:14382/udp
# feed NymexCrudeAndCrudeRefinedOptions: 239.255.31.83:14383/udp
# feed NymexNatGasAndOtherNonCrudeEnergyFutures: 239.255.31.86:14386/udp
# feed BmdFutures: 239.255.31.130:14430/udp

ENTRYPOINT ["./cme_simulator"]
CMD ["--serve"]
