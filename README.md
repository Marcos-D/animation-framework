# CSE169 Animation Framework (Starter)

## Build (Windows, PowerShell)
From the repo root:

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

## Run
Run from `build` so the shaders copy is found:

```powershell
cd .\build
.\Debug\menv.exe Debug\wasp.skel Debug\wasp.skin
```

Other samples:

```powershell
.\Debug\menv.exe Debug\tube.skel Debug\tube.skin
.\Debug\menv.exe Debug\dragon.skel
.\Debug\menv.exe Debug\test.skel
```

If you want to run from `build\Debug`, make sure `build\Debug\shaders` exists
(copy the `shaders` folder there) or run from `build` as shown above.
