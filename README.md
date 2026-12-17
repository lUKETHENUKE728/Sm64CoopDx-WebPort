# sm64coopdx for the browser (WebAssembly)

Patch kit that builds the open-source sm64coopdx engine with Emscripten. No game assets are included:
the page asks for your own vanilla **US** ROM, checks its MD5, and keeps it in your browser's
IndexedDB (never uploaded). Saves and config persist the same way.

## Build
    ./build-web.sh            # clones the repo, applies the patch, builds Lua + the game
    python3 dist/serve.py     # http://localhost:8000

Requires an Emscripten toolchain on PATH (tested: emscripten 3.1.58 with binaryen 117, from conda-forge),
plus git, make, python3 and hexdump.

## What the patch does
- Makefile: `TARGET_WEB=1` target (emcc/em++, SDL2 + WebGL via ports, -O2, preloads lang/mods/palettes/dynos,
  turns off Discord SDK, CoopNet, updater, curl; links a Lua 5.3 built from source).
- pc_main.c: browser main loop (`emscripten_set_main_loop`): fixed-rate game tick plus one interpolated frame per animation frame.
- gfx_opengl.c: VAO calls mapped to the WebGL OES extension.
- platform.c: fixed resource path (`/app`) since there is no /proc.
- update_checker.c: stubbed on web.
- web/shell.html: ROM picker (accepts .z64/.v64/.n64), IndexedDB persistence, starts the game.

## Not done / not verified
- Compiles and links cleanly, but it has NOT been run in a browser yet. Expect runtime fixes
  (audio, input mapping, WebGL shader/GLES differences, memory).
- Networking: the browser has no UDP and cannot host. Online co-op needs a WebSocket transport and a relay or
  dedicated server (stage 2, not included). Single-player/local only for now.
- Single-threaded: the game's loading thread falls back to synchronous init, so the page may freeze briefly while loading.
- ~25 MB wasm + ~30 MB data (built-in mods).
