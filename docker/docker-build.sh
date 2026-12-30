#!/usr/bin/env bash
set -euo pipefail
source "$(dirname -- "$0")/common.sh"
args=()
if [[ -n ${APT_MIRROR:-} ]]; then
    args+=(--build-arg "APT_MIRROR=${APT_MIRROR%/}")
fi
exec docker build "${args[@]}" -f "$root/docker/Dockerfile" -t "$image" "$root"
