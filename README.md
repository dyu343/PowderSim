# Overview
<img width="801" height="799" alt="image" src="https://github.com/user-attachments/assets/d42a2eff-77a8-4cfa-90c5-a540d0be4cb7" />

This project is a rendition of the classic falling sand simulator engine and grid-based cellular automata in general, where simple interactions create more complex emergent behaviour.

# Setup
## Install raylib submodule:
```powershell
git submodule update --init --recursive
```
## Build with CMake:
```powershell
cmake -B build -G<GENERATOR> -S.
cmake --build build
```
## To run:
```powershell
./build/game
```

