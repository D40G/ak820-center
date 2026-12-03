#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
kind=${1:?format required}; target=${2:?target required}; tag=${3:?tag required}; out=${4:?output directory required}
[[ $tag =~ ^v([0-9]+\.[0-9]+\.[0-9]+)-experimental\.([1-9][0-9]*)$ ]] || { echo 'Use vX.Y.Z-experimental.N'; exit 2; }
version=${BASH_REMATCH[1]}; iteration=${BASH_REMATCH[2]}
mkdir -p "$out"; out=$(realpath "$out")
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
bash tests/run-offline.sh
cmake -S packaging/release -B "$work/build" -DCMAKE_BUILD_TYPE=Release -DRELEASE_VERSION="$version" -DRELEASE_ITERATION="$iteration"
cmake --build "$work/build" --parallel "$(nproc)"
case "$kind" in
  deb|rpm)
    generator=${kind^^}
    cpack --config "$work/build/CPackConfig.cmake" -G "$generator" -B "$work/packages"
    shopt -s nullglob
    files=("$work/packages/"*."$kind")
    ((${#files[@]} == 1)) || { echo 'Expected exactly one package'; exit 1; }
    cp "${files[0]}" "$out/ak820-center-${tag#v}-${target}-x86_64.$kind"
    ;;
  appimage)
    : "${LINUXDEPLOY_SHA256:?Set reviewed linuxdeploy checksum in repository variables}"
    : "${LINUXDEPLOY_QT_SHA256:?Set reviewed Qt plugin checksum in repository variables}"
    # URL is upstream's rolling release; required hashes make unexpected changes fail closed.
    curl -fL --retry 3 -o "$work/linuxdeploy-x86_64.AppImage" https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage
    curl -fL --retry 3 -o "$work/linuxdeploy-plugin-qt-x86_64.AppImage" https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/continuous/linuxdeploy-plugin-qt-x86_64.AppImage
    (cd "$work"; printf '%s  %s\n' "$LINUXDEPLOY_SHA256" linuxdeploy-x86_64.AppImage "$LINUXDEPLOY_QT_SHA256" linuxdeploy-plugin-qt-x86_64.AppImage | sha256sum -c -)
    chmod +x "$work/"*.AppImage
    DESTDIR="$work/AppDir" cmake --install "$work/build" --prefix /usr
    # Portable image must not imply that udev rules were installed on the host.
    rm -f "$work/AppDir/usr/lib/udev/rules.d/70-ak820-center-wired.rules"
    export QMAKE=$(command -v qmake6 || echo /usr/lib/qt6/bin/qmake)
    export APPIMAGE_EXTRACT_AND_RUN=1
    export PATH="$work:$PATH"
    export LDAI_OUTPUT="$out/AK820-Center-${tag#v}-x86_64.AppImage"
    # Preserve distro copyright notices for the build's bundled library review.
    mkdir -p "$work/AppDir/usr/share/doc/ak820-center/bundled-notices"
    for notice in /usr/share/doc/libqt6*/copyright /usr/share/doc/libhidapi*/copyright; do
        if [[ -f $notice ]]; then
            cp "$notice" "$work/AppDir/usr/share/doc/ak820-center/bundled-notices/$(basename "$(dirname "$notice")").copyright"
        fi
    done
    args=(--executable AppDir/usr/bin/ak820-center)
    if [[ -x "$work/AppDir/usr/bin/ak820ctl" ]]; then args+=(--executable AppDir/usr/bin/ak820ctl); fi
    (cd "$work"; ./linuxdeploy-x86_64.AppImage --appdir AppDir "${args[@]}" --desktop-file AppDir/usr/share/applications/ak820-center.desktop --icon-file AppDir/usr/share/icons/hicolor/256x256/apps/ak820-center.png --plugin qt --output appimage)
    test -s "$LDAI_OUTPUT"
    cp packaging/release/70-ak820-center-wired.rules "$out/"
    ;;
  *) echo "Unknown format $kind"; exit 2;;
esac
