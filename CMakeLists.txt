cmake_minimum_required(VERSION 3.22)

project(MyObjectModelApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CMAKE_AUTOMOC ON)


# Find Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml)

qt_standard_project_setup(REQUIRES 6.9)

#qt_policy(SET QTP0001 NEW)
#qt_policy(SET QTP0004 NEW)

# Collect C++ sources
set(SOURCES
    main.cpp
    myobjectmodel.cpp
    myobjectmodel.h
)

# Gather QML files
file(GLOB QML_FILES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/*.qml)

# Add executable
qt_add_executable(MyObjectModelExec
    WIN32
    MACOSX_BUNDLE
    ${SOURCES}
)

# QML resources
qt_add_qml_module(MyObjectModelExec
    URI MyObjectModel
    QML_FILES
        main.qml
        MyObjectDelegate.qml
        MyObjectView.qml
)

# Link Qt6 libraries
target_link_libraries(MyObjectModelExec PRIVATE Qt6::Core Qt6::Gui Qt6::Quick Qt6::Qml)

# Platform-specific configuration
if(ANDROID)
    set_property(TARGET MyObjectModelExec PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/android")
    set(CMAKE_ANDROID_ARCH_ABI arm64-v8a)
    # Additional Android-specific settings here
elseif(IOS)
    set(CMAKE_OSX_SYSROOT iphoneos)
    set_target_properties(MyObjectModelExec PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER my.domain.MyObjectModelApp
        XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    )
    # iOS specific resources can be added here
elseif(APPLE)
    set_target_properties(MyObjectModelExec PROPERTIES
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
install(TARGETS MyObjectModelExec
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_qml_app_script(
    TARGET MyObjectModelExec
    OUTPUT_SCRIPT deploy_script
    MACOS_BUNDLE_POST_BUILD
    NO_UNSUPPORTED_PLATFORM_ERROR
    DEPLOY_USER_QML_MODULES_ON_UNSUPPORTED_PLATFORM
)
install(SCRIPT ${deploy_script})

include(InstallRequiredSystemLibraries)
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_VERSION_MAJOR "1")
set(CPACK_PACKAGE_VERSION_MINOR "0")
set(CPACK_PACKAGE_VERSION_PATCH "0")
set(CPACK_GENERATOR "DEB;TGZ") # Add RPM, ZIP, etc. as needed
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Your Name") # required for DEB
include(CPack)