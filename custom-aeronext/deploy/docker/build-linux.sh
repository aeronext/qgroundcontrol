#!/usr/bin/env bash
# NextControl (QGC v4.4.5 ベース) を Docker で Linux 向けにビルドし、AppImage を作る。
#   使い方: bash custom-aeronext/deploy/docker/build-linux.sh
#   成果物: build-v4.4.5/package/NextControl.AppImage
#
# v4.4 系の qmake ビルドはカスタムディレクトリ名が "custom" 固定のため、
# リポジトリ直下に custom -> custom-aeronext のシンボリックリンクを作ってからビルドする。
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CUSTOM_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
SOURCE_DIR="$(cd "${CUSTOM_DIR}/.." && pwd)"
BUILD_DIR="${BUILD_DIR:-${SOURCE_DIR}/build-v4.4.5}"
IMAGE_NAME="${IMAGE_NAME:-qgc-v4.4.5-linux}"
CUSTOM_NAME="$(basename "${CUSTOM_DIR}")"

if [[ -e "${SOURCE_DIR}/custom" && ! -L "${SOURCE_DIR}/custom" ]]; then
    echo "エラー: ${SOURCE_DIR}/custom がシンボリックリンクではありません。退避してから再実行してください。" >&2
    exit 1
fi
ln -sfn "${CUSTOM_NAME}" "${SOURCE_DIR}/custom"

git -C "${SOURCE_DIR}" submodule update --init --recursive

docker build --file "${SOURCE_DIR}/deploy/docker/Dockerfile-build-linux" -t "${IMAGE_NAME}" "${SOURCE_DIR}"

mkdir -p "${BUILD_DIR}"
docker run --rm \
    --cap-add SYS_ADMIN --device /dev/fuse --security-opt apparmor:unconfined \
    -v "${SOURCE_DIR}:/project/source" \
    -v "${BUILD_DIR}:/project/build" \
    -e QGC_CUSTOM_APP_NAME=NextControl \
    -e QGC_CUSTOM_BINARY_NAME=NextControl \
    -e QGC_CUSTOM_LINUX_START_SH=/project/source/custom/deploy/qgroundcontrol-start.sh \
    -e QGC_CUSTOM_APP_ICON=/project/source/custom/res/Images/CustomAppIcon.png \
    -e QGC_CUSTOM_APP_ICON_NAME=CustomAppIcon \
    -e APPIMAGE_EXTRACT_AND_RUN=1 \
    "${IMAGE_NAME}" \
    bash -c 'set -e
        cd /project/build
        qmake -r /project/source/qgroundcontrol.pro CONFIG+=installer CONFIG+=release CONFIG+=StableBuild
        make -j"$(nproc)"
        /project/source/deploy/create_linux_appimage.sh /project/source ./staging ./package'

echo "完了: ${BUILD_DIR}/package/NextControl.AppImage"
