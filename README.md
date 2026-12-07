# Cursed Clash

A C++17 / raylib 3D spectator-fight prototype. Azure and Wraith battle automatically while you watch, orbit the camera, zoom, pause, and restart.

## Requirements
- C++17 compiler
- CMake 3.16+
- Internet access on the first configure (CMake downloads raylib 5.5)

## Build
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
./build/cursed_clash
```

## Android with Termux + Termux:X11
Install the Termux:X11 Android app and its Termux package. In Termux:
```sh
pkg update
pkg install x11-repo
pkg install termux-x11-nightly
pkg install clang cmake git make pkg-config
pkg install mesa-dev libx11 libxcursor libxrandr libxinerama libxi
termux-x11 :1 &
```
Open the Termux:X11 app. In another Termux session:
```sh
export DISPLAY=:1
git clone https://github.com/trevin60/Cursed-Clash.git
cd Cursed-Clash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
./build/cursed_clash
```
Graphics support varies by Android device and Termux:X11 configuration.

## Controls
- **P** — pause / resume
- **R** — restart match
- **Right mouse drag** — orbit camera
- **Mouse wheel** — zoom
- **Home** — reset camera

This is an early prototype. Combat is simulated and sound effects are procedural.
