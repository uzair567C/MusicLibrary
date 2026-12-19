# Music Library

A C++17 and raylib desktop interface for a music library and playlist manager. The preview has sample tracks, a live search box, a playlist preview and playback controls. Playback controls update the screen. Audio streaming, persistence and playlist editing are exercises in the backend roadmap.

## Run the interface

On Windows, install Visual Studio or Build Tools with the **Desktop development with C++** workload and a Windows SDK. The build uses the included x64 raylib library.

```powershell
.\build.cmd
.\build\MusicLibrary.exe
```

On Linux, install a C++ compiler, GNU Make, pkg-config and a desktop build of raylib 5.5 or newer. The raylib development files must provide `raylib.pc` to pkg-config. Use `pkg-config --modversion raylib` to check. The Linux target uses the system raylib and never links the bundled Windows library.

```sh
make
make run
```

For a custom raylib location, set `PKG_CONFIG_PATH` or pass `RAYLIB_CFLAGS` and `RAYLIB_LIBS` to Make. On Windows, GNU Make delegates to the build script. In VS Code, Ctrl+Shift+B builds the GUI.

## Try search

1. Click the search box or press Ctrl+F. Type `qizil` to match Hum and Har Baar by artist.
2. Use Up or Down to highlight a track and Tab to copy its title into the field.
3. Press Enter or click a row to load it into the preview controls. Escape leaves the input field.

## Continue development

- GUI entry point and sample tracks are in [src/main.cpp](src/main.cpp).
- Existing and planned custom containers are in [src/data_structures](src/data_structures).
- The backend files contain TODO comments and compile alongside the GUI. Read [TODO.md](TODO.md) for functions, data flow and integration steps.
- Read [issues.md](issues.md) for the fixes and remaining issues.
- Open the [animated teaching guide](docs/index.html) in your browser for DSA examples.

Run the original DSA demo with `build.cmd test` on Windows or `make test` on Linux. It builds independently of raylib. Some of its output intentionally demonstrates empty containers and overflow.
