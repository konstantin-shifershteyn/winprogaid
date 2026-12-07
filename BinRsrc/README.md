# WinProgAid DLL Source Code (`/BinRsrc/`)

This folder contains the Microsoft Visual Studio 2022 (MSVC2022) solution used to compile the 32-bit and 64-bit support DLLs for the WinProgAid Toolkit.

---

## Preparation & Environment Variables

This project uses Microsoft MFC classes, so the MFC components must be installed *(use **Visual Studio Installer** to add `C++ MFC for latest v143 build tools (x86 & x64)`)*.


Before opening the solution in MSVC2022, you **MUST** define the following Windows Environment Variables on your system. These are required so the compiler can locate the necessary National Instruments LabVIEW External Code Interface (`cintools`) headers and libraries:

* **`CINTOOLSDIR32`** = Path to your 32-bit LabVIEW `cintools` directory (used to build the 32-bit DLL).
* **`CINTOOLSDIR64`** = Path to your 64-bit LabVIEW `cintools` directory (used to build the 64-bit DLL).

### Examples:
```text
CINTOOLSDIR32 = C:\Program Files (x86)\National Instruments\LabVIEW 2021\cintools
CINTOOLSDIR64 = C:\Program Files\National Instruments\LabVIEW 2021\cintools

# Or if using custom directory shortcuts:
CINTOOLSDIR32 = C:\LVTools\LV2021_32\cintools
CINTOOLSDIR64 = C:\LVTools\LV2021_64\cintools
```

---

## Source Files

* `WinProgAid.sln` - The primary MSVC2022 solution file used to manage and build the DLLs.
* `copy-dll.bat` - A batch script you can run post-build to automatically copy the compiled DLLs to the exact location where the LabVIEW source VIs expect them (`..\vi.lib\addons\WinProgAid`).

---

## Build Artifacts & Temporary Folders

The following subdirectories are dynamically generated during the compilation process and should **not** be tracked or uploaded to the GitHub repository:

### Custom Project Output Folders:
* `/_Intermediate/` - Contains intermediate object and compiler state files.
* `/_Release/` - Target folder for the compiled `WinProgAid32.dll` and `WinProgAid64.dll` binaries.

### Standard Visual Studio Cache Folders:
* `/.vs/` - Local user settings and workspace cache.
* `/ipch/` - IntelliSense precompiled header caches.

*(Note: These build folders are pre-configured to be ignored by the repository's `.gitignore` file to ensure a clean codebase).*


