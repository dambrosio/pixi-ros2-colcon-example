#!/bin/bash
set -e

# source /app/.pixi/envs/default/local_setup.bash
eval "$(pixi shell-hook -e runtime --as-is -s bash)"

# Not sure why I have to do local setup here vs setup.bash but without I get
# not found: "/app/.pixi/envs/dev/local_setup.bash"
# shellcheck source=/dev/null
source /app/tarp/local_setup.bash

exec "$@"
