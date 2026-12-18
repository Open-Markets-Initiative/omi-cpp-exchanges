# The Nasdaq Stock Market Production venue as an image of binaries already built, for its scenarios (scenarios/*/run.sh stages
# rootfs/ beside this): the runtime they need and nothing to compile, so a scenario does not build the tree again.
FROM ubuntu:24.04

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends libboost-program-options1.83.0 tzdata \
 && rm -rf /var/lib/apt/lists/*

COPY rootfs/ /
WORKDIR /venue
