# UnlockJobPoints Plugin

Ashita v4 plugin that patches two specific memory addresses to enable the Job Points menu at level 75 on private servers with a level 75 cap.

## What it Does

This plugin patches two memory addresses on load:
1. **JP Menu Main Check** (0x046D84F7) - Enables access to the Job Points menu
2. **Per-Job Level Check** (0x046D9BA6) - Enables individual jobs within the JP menu

Both addresses are changed from `0x63` (99) to `0x4B` (75) to allow the JP menu to function at level 75.

## Server Requirements

This plugin is the **client-side** component. Your server also needs:
- The **JOB_BREAKER** key item system to gate JP access
- Modified `job_points.cpp` to check for JOB_BREAKER key item
- Adjusted JP spending/capacity logic for level 75 characters

See the server-side changes on the `lvl-75-job-points` branch.

## Building

### Prerequisites
- Visual Studio 2019 or later (with C++ Desktop Development workload)
- Windows SDK

### Using CMake

```bash
cd /path/to/Ashita-v4beta/plugins/unlockjobpoints
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A Win32
cmake --build . --config Release
```

### Using Visual Studio directly

1. Open Visual Studio
2. Create a new "Dynamic-Link Library (DLL)" project
3. Add `UnlockJobPoints.cpp` and `UnlockJobPoints.h` to the project
4. Set the include path to `../sdk`
5. Set the platform to x86 (32-bit)
6. Build as Release

### Output

The compiled `unlockjobpoints.dll` should be placed in the `Ashita/plugins/` directory.

## Usage

### Loading the Plugin
```
/load unlockjobpoints
```

Or add to your script:
```
/load unlockjobpoints
```

### Commands

| Command | Description |
|---------|-------------|
| `/ujp help` | Show available commands |
| `/ujp status` | Show current patch status |
| `/ujp patch` | Re-apply patches if needed |
| `/ujp restore` | Restore original memory values |
| `/ujp debug` | Toggle debug output |

## Technical Details

- Plugin applies patches on load using `VirtualProtect` for memory protection handling
- Original bytes are stored and restored on plugin unload
- Memory addresses are hardcoded based on the current FFXI client version

## Version History

- **3.0.0** - Initial plugin version (converted from Lua addon)

## License

MIT License
