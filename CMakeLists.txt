cmake_minimum_required(VERSION 3.22)

project(MyObjectModelApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 packages
find_package(Qt6 COMPONENTS Core Quick REQUIRED)

# Collect C++ sources
set(SOURCES
    main.cpp
    myobjectmodel.cpp
    myobjectmodel.h
)

# Gather QML files
file(GLOB QML_FILES qml/*.qml)

# Add executable
qt_add_executable(MyObjectModelApp
    ${SOURCES}
)

# QML resources
qt_add_qml_module(MyObjectModelApp
    URI MyObjectModelApp
    VERSION 1.0
    QML_FILES
        ${QML_FILES}
)

# Link Qt6 libraries
target_link_libraries(MyObjectModelApp PRIVATE Qt6::Core Qt6::Quick)

# Platform-specific configuration
if(ANDROID)
    set_property(TARGET MyObjectModelApp PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/android")
    set(CMAKE_ANDROID_ARCH_ABI arm64-v8a)
    # Additional Android-specific settings here
elseif(IOS)
    set(CMAKE_OSX_SYSROOT iphoneos)
    set_target_properties(MyObjectModelApp PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER my.domain.MyObjectModelApp
        XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    )
    # iOS specific resources can be added here
elseif(APPLE)
    set_target_properties(MyObjectModelApp PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER my.domain.MyObjectModelApp
        MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
    )
    # macOS-specific configuration here
elseif(UNIX)
    # Linux-specific configuration (if needed)
endif()

# Installation
install(TARGETS MyObjectModelApp
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)