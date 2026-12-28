# BomberClone for ArcaOS / OS/2

BomberClone is an open-source clone of the classic Bomberman game. This is the
ArcaOS / OS/2 port based on upstream version 0.11.9.

![BomberClone ScreenShot](/doc/BomberClone.png)

## 0.12.0r2 (SDL3)

* **Ctrl+X** quits the game.
* **Alt+Enter** switches between full screen and window.

## Version

**0.12.0** (SDL3), based on upstream 0.11.9.

`bldlevel bomberclone.exe` shows the version of a build.

## License

GNU GPL v2 — see `COPYING` for the full text.

## Requirements

- ArcaOS 5.x (or OS/2 Warp 4.5 with the appropriate runtime libraries)
- SDL3 for ArcaOS (`sdl3.dll`, currently an alpha port)
- SDL3\_image (`sdl3img.dll`)
- SDL3\_mixer (`sdl3mix.dll`) built with libxmp, for the XM/MOD music

## How to Build

Run `compile.cmd` (GCC / EMX).  It builds `bomberclone.exe`, copies the three
SDL3 DLLs next to it and writes `compile.log`.

The makefile expects the SDL3 for OS/2 build tree in `../../LIBs/LIB-SDL3`;
set `SDL3DIR` to use another location.  All source files are compiled with
`-O2 -mstackrealign -Wall`.

## How to Run

```
bomberclone.exe
```

Game data must be located in the `data/` subdirectory next to the executable.

### Keyboard shortcuts

| Key         | Action                        |
|-------------|-------------------------------|
| Arrow keys  | Move                          |
| Space       | Drop bomb                     |
| F8          | Toggle fullscreen             |
| Alt+Enter   | Toggle fullscreen             |
| Ctrl+X      | Quit                          |

## Known Issues

### Network

- Starting a LAN network game requires the **Notify Gamemaster** option to be
  disabled.
- Multiplayer compares the network protocol version, which is still 0.11.9, so
  0.12.0 should be able to play with 0.11.9 builds.  This has not been tested.
- The game uses UDP port 11000 by default. Make sure this port is open if
  playing over a network.

## ArcaOS Port — Change Log

### 0.12.0 (2026-12-26)

- Moved from SDL2 to SDL3, SDL3\_image and SDL3\_mixer.
- XM and MOD music plays, using an `sdl3mix.dll` built with libxmp.
- The window is created from window properties so that it starts centred.
- The game now closes the mixer and calls `SDL_Quit()` on exit.
- Added a BLDLEVEL signature to `bomberclone.exe`.

### Release 1 (2026-08-18) — upstream 0.11.9.1

#### SDL1 → SDL2 Migration

- Replaced `SDL_SetVideoMode` with `SDL_CreateWindow` + `SDL_GetWindowSurface`.
- Updated `SDL_Init` flags to SDL2 equivalents.
- Replaced deprecated SDL1 surface, event, and timer APIs throughout.
- Updated `SDL_mixer` calls to the SDL2\_mixer API.
- Updated `SDL_image` calls to the SDL2\_image API.
- Keyboard input migrated from `SDL_GetKeyState` to `SDL_GetKeyboardState`
  with `SDL_Scancode` indices (replaces `SDLK_*` index arithmetic).
- Added `makefile.os2` for building with GCC / EMX on ArcaOS.

#### Fullscreen Scaling Fix

- Introduced a fixed-size **virtual back buffer** (`gfx.screen`) allocated with
  `SDL_CreateRGBSurface` at the game's native resolution.  All game rendering
  targets this surface unchanged.
- Added `gfx_present()`: blits the virtual buffer to the real window surface
  with aspect-ratio-preserving `SDL_BlitScaled` when the window is larger than
  the native resolution (fullscreen), or a plain `SDL_BlitSurface` in windowed
  mode, then calls `SDL_UpdateWindowSurface`.  This is the same pattern used by
  the Abe's Amazing Adventure SDL2 port.
- `gfx_blitupdaterectdraw()` now calls `gfx_present()` instead of
  `SDL_UpdateWindowSurfaceRects`.
- All scattered `SDL_UpdateWindowSurface(gfx.window)` calls in `game.c`,
  `mapmenu.c`, `configuration.c`, `multiwait.c`, and `network.c` replaced with
  `gfx_present()`.
- Fullscreen toggle sites (`sysfunc.c` Alt+Enter, `game.c` F8 / BCK\_fullscreen,
  `multiwait.c` BCK\_fullscreen): removed the stale
  `gfx.screen = SDL_GetWindowSurface()` re-assignment that overwrote the virtual
  buffer pointer; added an immediate `gfx_present()` call so the screen repaints
  at the moment of the toggle rather than on the next game-loop frame.

#### Compiler Warning Fixes (GCC 9.2 `-Wall`)

- **`extern inline` in headers** (`sysfunc.h`, `gfx.h`, `menu.h`, `single.h`,
  `player.h`, `bomb.h`): removed `inline` from forward declarations to silence
  "declared but never defined" warnings.
- **`-Wunused-but-set-variable`**: removed dead local variables and their
  assignments in `bomb.c` (`dist`), `gfx.c` (`ssfkt`), `mapmenu.c` (`x`),
  `netsrvlist.c` (`srvlst_entry`), `player.c` (`xs`, `coll_speed`, `oldm`,
  `oldd`), `single.c` (`aiplayer`), `tileset.c` (`sfkt`).
- **`-Wrestrict` / self-aliasing `sprintf`**: fixed cases where source and
  destination buffers aliased in `debug.c`, `netsrvlist.c`, and
  `ogcache-client.c` using the pointer-offset pattern or a temporary buffer.
- **`-Wformat-overflow`**: converted `sprintf` to `snprintf` with correct buffer
  size in `configuration.c`, `font.c`, `gfx.c`, `map.c`, `mapmenu.c`,
  `sound.c`, `tileset.c`, and others.
- **`-Wstringop-truncation`**: replaced `strncpy` with `snprintf` in
  `broadcast.c`, `configuration.c`, `menu*.c` (6 files), `ogcache-client.c`,
  `packets.c`, `sysfunc.c`, `tileset.c`, `udp.c`.
- **`-Wmisleading-indentation`**: added explicit braces to ambiguous `if` / `for`
  bodies in `chat.c`, `field.c`, `gfxpixelimage.c`, `map.c`, `mapmenu.c`,
  `netmenu.c`, `packets.c`, `player.c`, `single.c`.
- **`memcpy` on overlapping memory** (`chat.c`): replaced with `memmove`.
- **Removed unused mask variables** in `gfxpixelimage.c` (`rmask`, `gmask`,
  `bmask`, `amask`) along with the dead `#if SDL_BYTEORDER` assignment block.

## Authors

- Original game: Steffen Pohle — steffen@bomberclone.de
- ArcaOS / OS/2 port: Andrey Vasilkin

## Links

- Upstream project: https://www.bomberclone.de/
- Source: http://sourceforge.net/projects/bomberclone
- ArcaOS Port: https://github.com/OS2World/GAME-SDL-ACTION-BomberClone
