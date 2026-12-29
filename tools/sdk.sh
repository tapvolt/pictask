#!/bin/sh
set -eu
archive=$(mktemp)
trap 'rm -f "$archive"' EXIT
curl -fLsS https://github.com/AmigaPorts/m68k-amigaos-gcc/releases/download/v16.2-rc29/m68k-amigaos-gcc-16.2-rc29-x86_64-linux.tar.xz -o "$archive"
echo "8dfc9510f01e52cc020a5a86a86a52090ff94fe2484f70113f8b813819d78bc9  $archive" | sha256sum -c -
mkdir -p .sdk
tar xJf "$archive" -C .sdk --strip-components=1
