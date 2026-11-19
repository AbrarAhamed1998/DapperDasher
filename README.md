# DapperDasher
C++ and Raylib course project.

## Run on Windows

1. Install raylib in `C:\raylib` using the Windows installer/toolchain.
2. Open `main.code-workspace` in VS Code.
3. Press `F5` and select **Debug**, or select **Run** for a release build.

From a terminal, build with:

```powershell
& 'C:\raylib\w64devkit\bin\mingw32-make.exe' 'RAYLIB_PATH=C:/raylib/raylib' 'PROJECT_NAME=dapper' 'OBJS=*.cpp'
```

Then launch `dapper.exe` from the repository root so the relative `textures/`
paths resolve correctly.
