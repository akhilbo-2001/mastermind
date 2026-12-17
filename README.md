# Mastermind

A code-breaking game. The game logic is written in C and runs in the browser through WebAssembly; the interface is HTML, CSS and JavaScript.

**Play:** https://akhilbo-2001.github.io/mastermind/

## Files
- `game.c`, `game.h`: core logic in C
- `main.c`: terminal version, saves stats with C file handling
- `index.html`: web interface
- `mastermind.wasm`: compiled from `game.c`

## Terminal version
    gcc main.c game.c -o mastermind && ./mastermind

## Rebuild the web module
    pip install ziglang
    python -m ziglang cc -target wasm32-freestanding -O2 -nostdlib -Wl,--no-entry -Wl,--export=new_game -Wl,--export=set_digit -Wl,--export=check_guess -Wl,--export=attempts_used -Wl,--export=secret_digit -Wl,--export=rank_of game.c -o mastermind.wasm

## Run locally
    python -m http.server
Then open http://localhost:8000
