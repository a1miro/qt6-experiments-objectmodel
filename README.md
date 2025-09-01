# MyObjectModel Qt Example

This project demonstrates a custom QAbstractListModel implementation in C++ with integration into QML using Qt 6. It is part of the Qt6Book examples and showcases how to expose C++ models to QML, use custom delegates, and interact with data from QML views.

## Features
- Custom C++ model (`MyObjectModel`) derived from QAbstractListModel
- QML integration for displaying and manipulating model data
- Example QML views and delegates
- CMake-based build system

## Project Structure
- `main.cpp` — Application entry point
- `myobjectmodel.h/cpp` — Custom model implementation
- `MyObjectDelegate.qml` — QML delegate for displaying model items
- `MyObjectView.qml` — QML view for the model
- `main.qml` — Main QML file
- `qml.qrc` — Qt resource file for QML assets
- `build/` — Build output directory

## Building and Running

### Prerequisites
- Qt 6 (with QML and Qt Quick modules)
- CMake 3.16+
- C++17 compatible compiler

### Build Steps

```bash
cmake -B build
cmake -b build -j12
.build/MyObjectModelExec
```

### Install 

Installing at local directory installdir

```bash
cmake --install build --prefix $PWD/installdir
```

### Generating platform package

```bash
cmake --build build --target package
```

On ubuntu it will generate a debian package at the ***build*** folder.



## Usage
After building, run the executable. The QML UI will display a list view backed by the custom C++ model. You can interact with the model from QML, add or remove items, and see updates reflected in the UI.

## License
See `LICENSE` file for details.

## References
- [Qt Documentation: Model/View Programming](https://doc.qt.io/qt-6/model-view-programming.html)
- [Qt Documentation: Integrating C++ with QML](https://doc.qt.io/qt-6/qtqml-cppintegration-topic.html)
