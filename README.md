# WinProgAid Toolkit for LabVIEW

Copyright (c) 2009-2026 Konstantin Shifershteyn. Licensed under the MIT License.

## Introduction

WinProgAid Toolkit includes VIs that expand developer capabilities for creating applications on the Windows platform (both 32-bit and 64-bit).

#### The main areas it covers include:
* Interactive, event-driven icons and notifications in the Windows System Tray, with support for mouse click handling, menus, tooltips, and balloons.
* Runtime menu control and event-driven pop-up menu tracking.
* Asynchronous, event-driven timers.
* System power status monitoring and event-driven handling.
* Single Application Instance Helper.
* Windows message posting and asynchronous receiving.
* Reading icons from files and icons associated with file types.
* Other system utilities.

## Formats, Tools and Requirements
To open, modify, or rebuild the various components of this toolkit, the following environment tools are used:
* **LabVIEW Version:** All LabVIEW VIs in this repository are saved natively in **LabVIEW 2021** format, with the exception of a **small number** of build helper VIs saved in **LabVIEW 2014**.
* **C++ Code Compiler:** MS Visual Studio 2022 is used to compile the support DLLs from the C++ source code. The project uses MFC components that need to be installed with Visual Studio.
* **Distribution Package Compatibility:** Pre-built VIPM distribution packages contain VIs saved for **LabVIEW 2014** (32-bit and 64-bit) as the minimum supported version, while repository source files are maintained in LabVIEW 2021.

## No Dependencies & EU CRA Compliance
To simplify compliance tracking and risk assessments for commercial systems covered by the **EU Cyber Resilience Act (CRA)**, the dependency footprint of this toolkit is detailed below:

* **Zero Third-Party Dependencies:** Neither the LabVIEW VIs nor the support DLLs utilize, bundle, or rely on any third-party open-source libraries, external packages, or commercial software components.
* **Self-Contained support DLLs:** The support DLLs are compiled using the static runtime library option (`/MT`). The standard C Runtime (CRT) is fully embedded directly inside the compiled DLLs. This completely eliminates external dependencies on Microsoft Visual C++ Redistributable packages as well as any third-party libraries.
* **System API Interactivity:** From the Windows system APIs, the support DLLs call only **basic operational and thread synchronization functions**. The DLLs **do not invoke** APIs for networking, registry access, file system I/O, or external process execution.
* **Native LabVIEW Code:** All graphical source code consists exclusively of native LabVIEW primitives and standard functions.
* **Audit-Ready:** Because the full C++ source code and LabVIEW blocks are completely visible, the toolkit is 100% auditable for corporate Software Bill of Materials (SBOM) generation, supply-chain validation, and static code analysis.


## Licensing (MIT)
This project is completely open-source under the terms of the **MIT License** (see the full text in the accompanying `LICENSE` file). 

You are entirely free to download, install, modify, and build WinProgAid into your proprietary, closed-source commercial applications or distributed automated test systems without any legal restrictions. The only requirement is that the original copyright notice and permission notice remain intact within the source code and distributions.


## Support the Developer & Project
WinProgAid Toolkit is distributed **100% free of charge** to maximize adoption and accessibility across the global LabVIEW community. However, if WinProgAid saves your engineering team valuable hours or is actively used in your development or production, please consider supporting the author's efforts and ongoing work.

---

## Repository Structure

### Source files to build WinProgAid components
* `/BinRsrc/` - Original MSVC2022 C++ source code for the WinProgAid support DLLs. See the [/BinRsrc/README.md](/BinRsrc/README.md) file for details.

### Source files targeted to their respective LabVIEW directory locations
* `/Examples/` - Example VIs targeted to `<labview>\examples\`.
* `/vi.lib/` - Master toolkit VIs and palettes targeted to `<labview>\vi.lib\`.

### Building and Distribution
* `/__Build/` folder contains VIs and configuration files to build WinProgAid distribution packages for installation on end-user computers.
* `/__Deploy/` folder is the target for generating LabVIEW code that is used for building distribution packages. See the [/__Deploy/README.md](/__Deploy/README.md) file for details.
* `/__Packaged/` folder is the target for distribution packages you build. See the [/__Packaged/README.md](/__Packaged/README.md) file for details.
