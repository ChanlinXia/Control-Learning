#!/usr/bin/env bash
set -euo pipefail
source "$(dirname -- "$0")/common.sh"
terminal=(-i)
if [[ -t 0 && -t 1 ]]; then terminal+=(-t); fi
mode=headless
case ${1:-} in
    --exec)
        shift
        if (( $# == 0 )); then set -- bash; fi
        exec docker exec "${terminal[@]}" "$name" /ros_entrypoint.sh "$@" ;;
    --gui|--nvidia|--headless) mode=${1#--}; shift ;;
    --help|-h)
        echo "用法: $0 [--headless|--gui|--nvidia|--exec] [命令及参数...]"
        exit 0 ;;
esac

uid=$(id -u)
gid=$(id -g)
options=(
    --rm --init --name "$name" --shm-size=512m
    --user "$uid:$gid" --env HOME=/home/student
    --tmpfs "/home/student:uid=$uid,gid=$gid,mode=0700"
)
# Expose only the development trees. Images and Git metadata stay on the host.
mkdir -p "$root/build" "$root/results"
for part in CMakeLists.txt algorithms examples python ros_ws simulation platforms scripts tests build results; do
    options+=(--mount "type=bind,src=$root/$part,dst=/work/$part")
done

if [[ $mode != headless ]]; then
    : "${DISPLAY:?图形模式需要本地 X11 或 XWayland 会话}"
    cookie=$(mktemp)
    trap 'rm -f -- "$cookie"' EXIT
    xauth nlist "$DISPLAY" | sed 's/^..../ffff/' | xauth -f "$cookie" nmerge -
    if [[ ! -s $cookie ]]; then
        echo "无法获取 X11 授权，请在桌面终端中以普通用户运行。" >&2
        exit 1
    fi
    options+=(
        --env DISPLAY --env XAUTHORITY=/tmp/container.xauth
        --mount "type=bind,src=$cookie,dst=/tmp/container.xauth,readonly"
        --mount type=bind,src=/tmp/.X11-unix,dst=/tmp/.X11-unix,readonly
        --env QT_X11_NO_MITSHM=1
    )
    if [[ $mode == nvidia ]]; then
        options+=(--gpus all --env NVIDIA_DRIVER_CAPABILITIES=graphics,display,utility,compute)
    else
        options+=(--env LIBGL_ALWAYS_SOFTWARE=1)
    fi
fi

docker run "${terminal[@]}" "${options[@]}" "$image" "$@"
