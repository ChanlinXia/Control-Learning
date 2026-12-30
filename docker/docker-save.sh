#!/usr/bin/env bash
set -euo pipefail
source "$(dirname -- "$0")/common.sh"
# Require an existing directory so a missing external disk cannot be mistaken for it.
cd -- "${1:?指定已有的镜像备份目录}"
arch=$(docker image inspect --format '{{.Architecture}}' "$image")
file="${image//[:\/]/-}-$arch.tar.gz"
if [[ -e $file || -e $file.sha256 ]]; then
    echo "归档或校验文件已存在，请换目录或版本号。" >&2
    exit 1
fi
partial=$(mktemp .control-save.XXXXXX)
trap 'rm -f -- "$partial"' EXIT
docker image save "$image" | gzip -1 > "$partial"
mv -- "$partial" "$file"
sha256sum -- "$file" > "$file.sha256"
echo "$PWD/$file"
