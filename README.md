# xeyes_win32

A small, modular Win32 desktop-pet experiment inspired by `xeyes`.

![demo](./demo.png)

- `src/main.c`
  Thin process entry point that only boots the app.
- `src/app.[ch]`
  Application state, window lifecycle, message loop, and user interaction.
- `src/eye_math.[ch]`
  Eye layout, coordinate transforms, and pupil positioning math.
- `src/paint.[ch]`
  Double-buffered drawing and GDI rendering.

## How to Build

```cmd
msbuild .\xeyes_win32.vcxproj /p:Configuration=Release /p:Platform=x64
```

## Architecture Notes

- Native Win32 + GDI only, with no third-party dependencies.
- Intentionally small scope, without over-abstracting a tiny program.
- Split by responsibility instead of keeping everything in a single file.
- Leaves natural extension points for pet behaviors such as blinking, tray integration, edge docking, and click-through mode.

## Current Features

- Borderless topmost window
- Transparent background for a desktop-pet feel
- Left-click drag to move the pet
- Right-click exit menu
- Eyes track the global mouse cursor
- Geometry is driven by a logical coordinate space
