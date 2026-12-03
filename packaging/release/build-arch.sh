#!/usr/bin/env bash
set -euo pipefail
# Run inside a disposable Arch build container as root; makepkg itself runs unprivileged.
cd /src
tag=${1:?release tag required}
[[ $tag =~ ^v([0-9]+\.[0-9]+\.[0-9]+)-experimental\.([1-9][0-9]*)$ ]] || exit 2
version=${BASH_REMATCH[1]}; iteration=${BASH_REMATCH[2]}
pacman -Syu --noconfirm --needed base-devel cmake qt6-base hidapi git pkgconf
useradd -m builder
mkdir -p /home/builder/project
cp -a /src/. /home/builder/project/
cd /home/builder/project
# Only modify the disposable copy of the existing, hardware-tested local recipe.
sed -i -e "s/^pkgver=.*/pkgver=$version/" -e "s/^pkgrel=.*/pkgrel=0.$iteration/" -e 's@https://github.com/Twyx22/ak820-center@https://github.com/D40G/ak820-center@' -e 's@\$startdir/../99-ajazz-ak820pro.rules@\$startdir/../release/70-ak820-center-wired.rules@' -e 's@\$pkgdir/usr/lib/udev/rules.d/99-ajazz-ak820pro.rules@\$pkgdir/usr/lib/udev/rules.d/70-ak820-center-wired.rules@' packaging/local/PKGBUILD
chown -R builder:builder /home/builder/project
cd packaging/local
runuser -u builder -- makepkg --noconfirm --cleanbuild --force
shopt -s nullglob
files=(*.pkg.tar.zst)
((${#files[@]} == 1))
cp "${files[0]}" /out/
