#!/usr/bin/env bash
# Builds Lua 5.3 as a WebAssembly static library into lib/lua/web/liblua53.a
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=lib/lua/web
mkdir -p "$OUT" build/lua-src
if [ ! -d build/lua-src/lua ]; then
  git clone --depth 1 --branch v5.3.6 https://github.com/lua/lua.git build/lua-src/lua
fi
cd build/lua-src/lua
rm -f *.o
for f in *.c; do
  case "$f" in lua.c|luac.c|onelua.c) continue;; esac
  emcc -O2 -DLUA_USE_POSIX -c "$f" -o "${f%.c}.o"
done
emar rcs ../../../"$OUT"/liblua53.a *.o
echo "built $OUT/liblua53.a"
