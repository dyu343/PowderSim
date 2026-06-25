# Install packages with vcpkg:
```powershell
vcpkg install
```

# Build with Ninja:
```powershell
cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/vcpkg/scripts/buildsystems/vcpkg.cmake
i
cmake --build build
```
