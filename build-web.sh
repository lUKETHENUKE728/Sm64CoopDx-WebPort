#!/usr/bin/env bash
# Builds sm64coopdx for the browser.
# Needs: git, make, python3, hexdump (bsdextrautils), and an Emscripten toolchain on PATH
# (tested with emscripten 3.1.58 + binaryen 117; keep emcc and wasm-opt versions matched).
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
SRC="${1:-$HERE/sm64coopdx}"

command -v emcc >/dev/null || { echo "emcc not found: install/activate Emscripten first"; exit 1; }
if [ ! -d "$SRC" ]; then
  git clone https://github.com/coop-deluxe/sm64coopdx.git "$SRC"
fi
cd "$SRC"
if ! grep -q TARGET_WEB Makefile; then
  git apply "$HERE/sm64coopdx-web.patch" 2>/dev/null || patch -p1 < "$HERE/sm64coopdx-web.patch"
fi
mkdir -p web && cp "$HERE"/web/* web/ && chmod +x web/build-lua.sh
./web/build-lua.sh
make TARGET_WEB=1 VERSION=us -j"$(nproc)"

OUT="$HERE/dist"; rm -rf "$OUT"; mkdir -p "$OUT"
cp build/us_pc/sm64coopdx.{js,wasm,data} "$OUT"/
cp build/us_pc/sm64coopdx.html "$OUT/index.html"
cp web/logo.png "$OUT/"
cp "$HERE/serve.py" "$OUT/"
echo "Done. Run: python3 $OUT/serve.py   then open http://localhost:8000"
