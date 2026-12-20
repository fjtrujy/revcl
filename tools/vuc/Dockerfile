# Historical VUC tools are recovered and authenticated separately, not bundled.
# Pin the amd64 manifest rather than letting an ARM64 Docker cache select
# the wrong base when this historical build is run under emulation.
FROM debian:bookworm-slim@sha256:311f7a192fd9a92b165a86b32fa3aae9005b11849bfb1db2d4fd784559ee464f
RUN test "$(dpkg --print-architecture)" = amd64
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates cmake make python3 gcc-12 libc6-dev-i386 lib32stdc++6 \
    && rm -rf /var/lib/apt/lists/*
# The archived compiler predates multiarch include directories. Match the
# /usr/include/asm fallback present in the independently verified Linux guest.
RUN test -e /usr/include/asm || ln -s x86_64-linux-gnu/asm /usr/include/asm
WORKDIR /work
