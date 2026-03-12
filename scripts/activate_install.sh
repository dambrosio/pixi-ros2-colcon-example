#!/bin/sh

main() {
  # shellcheck disable=SC2154
  setup_sh="${PIXI_PROJECT_ROOT}/install/setup.sh"
  # shellcheck source=/dev/null
  if [ -f "${setup_sh}" ]; then
    . "${setup_sh}"
  fi
}

main "${@}"
