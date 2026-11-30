# XSCTreeData

A ManiVault custom data type and raw-data plugin for reference phylogenetic trees used by cross-species comparison tools. An `XSCTree` dataset stores the tree JSON and its leaf/species names, and exposes selection and serialization behavior through the ManiVault dataset API.

## Data model

The plugin registers the `XSCTree` data type and factory. The dataset implementation provides accessors for tree structure and leaf names, supports selection operations, and serializes its content through ManiVault variant maps. The `Reference tree details` actions expose the stored JSON and leaf identifiers for inspection. This repository defines the storage type; loading external formats is handled by a loader such as [`XSCLoaderPlugin`](../XSCLoaderPlugin/README.md).

## Follow the implementation

- [`src/XSCTreeData.h`](src/XSCTreeData.h): raw data, dataset, and factory declarations.
- [`src/XSCTreeData.cpp`](src/XSCTreeData.cpp): registration, dataset behavior, and serialization.
- [`src/InfoAction.cpp`](src/InfoAction.cpp): inspectable tree and leaf information.
- [`src/XSCTreeData.json`](src/XSCTreeData.json): registered data type metadata.
- [`CMakeLists.txt`](CMakeLists.txt): ManiVault and Qt dependencies.

## Build

Build with CMake 3.22+ in a ManiVault development environment with Qt 6 Widgets and WebEngineWidgets, ManiVault Core, and QtTooltipKit. The target requests C++17.

```powershell
cmake -S . -B build -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault"
cmake --build build --config Release
```
