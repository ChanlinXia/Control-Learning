#!/usr/bin/env bash
set -euo pipefail
archive=${1:?指定 .tar.gz 归档，旁边需有 .sha256 校验文件}
read -r expected _ < "$archive.sha256"
actual=$(sha256sum -- "$archive")
if [[ ${actual%% *} != "$expected" ]]; then
    echo "校验失败，已停止导入。" >&2
    exit 1
fi
docker image load --input "$archive"
