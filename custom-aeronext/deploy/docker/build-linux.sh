#!/usr/bin/env bash
# NextControl (custom-aeronext) を本家の Docker ビルド環境で Linux 向けにビルドする。
#   使い方: bash custom-aeronext/deploy/docker/build-linux.sh [Release|Debug|RelWithDebInfo|MinSizeRel]
#   成果物: build/ 以下（AppImage など）
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CUSTOM_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
SOURCE_DIR="$(cd "${CUSTOM_DIR}/.." && pwd)"

export QGC_CUSTOM_DIR="$(basename "${CUSTOM_DIR}")"
# run-docker.sh は uv があると uv 経由で起動するが、asdf の uv シム等で失敗することがあるため
# 標準ライブラリだけで動く run_docker.py を Python 3.12 以上で直接呼ぶ
PYTHON=""
for cand in python3.14 python3.13 python3.12 python3 /usr/bin/python3; do
    if command -v "${cand}" >/dev/null 2>&1 \
        && "${cand}" -c "import sys; sys.exit(sys.version_info < (3, 12))" 2>/dev/null; then
        PYTHON="${cand}"
        break
    fi
done
if [[ -z "${PYTHON}" ]]; then
    echo "エラー: Python 3.12 以上が見つかりません" >&2
    exit 1
fi
exec "${PYTHON}" "${SOURCE_DIR}/deploy/docker/run_docker.py" build ubuntu "${1:-Release}"
