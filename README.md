<table>
  <tr>
    <td valign="middle" style="border: none;">
      <img width="100" height="100" alt="image" src="https://github.com/user-attachments/assets/7261d805-eca0-4a1f-accc-6fb36eb2c977" />
    </td>
    <td valign="middle" style="border: none;">
      <h1>PowderSim</h1>
    </td>
  </tr>
</table>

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

