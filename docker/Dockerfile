# syntax=docker/dockerfile:1

# hadolint global ignore=DL3008

arg DEBIAN_FRONTEND=noninteractive
arg UBUNTU_SNAPSHOT_DATESTAMP=20260113
from ubuntu:noble-${UBUNTU_SNAPSHOT_DATESTAMP} as base

arg DEBIAN_FRONTEND

shell ["/bin/bash", "-o", "pipefail", "-c"]

# Remove default ubuntu user that is assigned UID/GID 1000 that can cause permission issues when
# running as non-root user in the container
run userdel -rf ubuntu

run --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
<<EOF
apt-get update
apt-get install -y --no-install-recommends ca-certificates
EOF

# Enable Ubuntu apt snapshot
# https://snapshot.ubuntu.com/
arg UBUNTU_SNAPSHOT_DATESTAMP
arg UBUNTU_SNAPSHOT_ID=${UBUNTU_SNAPSHOT_DATESTAMP}T000000Z
run sed -i "/URIs: http:/aSnapshot: ${UBUNTU_SNAPSHOT_ID}" /etc/apt/sources.list.d/ubuntu.sources

# Locale
# https://docs.ros.org/en/jazzy/Installation/Alternatives/Ubuntu-Development-Setup.html#set-locale
run --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
<<EOF
apt-get update
apt-get install -y --no-install-recommends locales
locale-gen en_US en_US.UTF-8
update-locale LC_ALL=en_US.UTF-8 LANG=en_US.UTF-8
EOF

env LANG=en_US.UTF-8

# Timezone
# https://dev.to/bitecode/set-timezone-in-your-docker-image-d22
run --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
<<EOF
apt-get update
apt-get install -y --no-install-recommends tzdata
ln -fs /usr/share/zoneinfo/Etc/UTC /etc/localtime
dpkg-reconfigure -f noninteractive tzdata
EOF

run --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
<<EOF
apt-get update
apt-get install -y --no-install-recommends \
    wget
EOF

from base as pixi

arg PIXI_VERSION=0.65.0
run <<EOF
wget -q -O /usr/local/bin/pixi \
    "https://github.com/prefix-dev/pixi/releases/download/v${PIXI_VERSION}/pixi-x86_64-unknown-linux-musl"
chmod +x /usr/local/bin/pixi
EOF

from base as builder

copy --from=pixi /usr/local/bin/pixi /usr/local/bin/pixi

workdir /app

copy pixi.toml pixi.lock ./
copy src/ ./src/
copy .colcon/docker-defaults.yaml .colcon/defaults.yaml
copy .sccache.toml ./

run --mount=type=cache,target=/root/.cache/rattler/cache,sharing=private \
    pixi install --locked -e runtime

# Intentionally create another layer for the dev dependencies so the runtime layer can be cached
# and copied separately in the runtime stage
# hadolint ignore=DL3059
run --mount=type=cache,target=/root/.cache/rattler/cache,sharing=private \
    pixi install --locked -e dev

arg COLCON_DEFAULTS_FILE=/app/.colcon/defaults.yaml
arg SCCACHE_CONF=/app/.sccache.toml
run --mount=type=cache,target=/root/.cache/sccache,sharing=private \
    pixi run -e dev colcon build

from base as runtime

copy --from=pixi /usr/local/bin/pixi /usr/local/bin/pixi

workdir /app
copy pixi.toml pixi.lock ./

# Ideally here we could copy --from the default(core) environment in one layer and overlay the
# runtime environment in another layer (using copy --from) to optimize caching on docker pull for
# dependencies that don't change often (core) from those that change more often (runtime). However,
# I dont believe pixi supports this sort of environment overlay since each environment is
# self-contained
copy --from=builder /app/.pixi/envs/runtime/ ./.pixi/envs/runtime/

copy --from=builder /app/tarp/ ./tarp/

copy docker/entrypoint.sh /app/entrypoint.sh

entrypoint ["/app/entrypoint.sh"]
cmd ["ros2", "run", "my_test_pkg", "my_test_node"]
