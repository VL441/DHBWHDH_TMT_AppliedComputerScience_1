# mingw-w64-x86_64
# Sample toolchain file for building for Windows from an Ubuntu Linux system.
#
# Typical usage:
#    *) install cross compiler: `sudo apt-get install mingw-w64`
#    *) cd build
#    *) cmake -DCMAKE_TOOLCHAIN_FILE=~/mingw-w64-x86_64.cmake ..
# This is free and unencumbered software released into the public domain.

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR "AMD64")
set(TOOLCHAIN_PREFIX x86_64-w64-mingw32)

# cross compilers to use for C, C++ and Fortran
set(CMAKE_C_COMPILER ${TOOLCHAIN_PREFIX}-gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PREFIX}-g++)
# set(CMAKE_Fortran_COMPILER ${TOOLCHAIN_PREFIX}-gfortran)
# set(CMAKE_RC_COMPILER ${TOOLCHAIN_PREFIX}-windres)

# target environment on the build host system
set(CMAKE_FIND_ROOT_PATH /usr/${TOOLCHAIN_PREFIX})

# modify default behavior of FIND_XXX() commands
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
# set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)


# Note: When cross-compiling (compiling for a platform other than the one you are on, such as WebAssembly or Android) and when using vanilla cmake, set CMAKE_TOOLCHAIN_FILE instead of search paths like Qt6_ROOT or CMAKE_PREFIX_PATH. On Linux, the toolchain file (specific to a particular target platform) is typically located at a path similar to this: "~/Qt/6.10.0/wasm_singlethread/lib/cmake/Qt6/qt.toolchain.cmake". It sets the required variables like CMAKE_PREFIX_PATH, CMAKE_FIND_ROOT_PATH, and QT_HOST_PATH.


# set(TARGET_SYSROOT ${CMAKE_FIND_ROOT_PATH})
# set(CMAKE_SYSROOT ${TARGET_SYSROOT})
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --sysroot=${TARGET_SYSROOT}")
# set(CMAKE_CXX_LINK_FLAGS "${CMAKE_CXX_LINK_FLAGS} --sysroot=${TARGET_SYSROOT}")

# set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -I${TARGET_SYSROOT}/include")
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -I${TARGET_SYSROOT}/include")

# set(CMAKE_C_COMPILE_OPTIONS_SYSROOT "--sysroot=")
# set(CMAKE_CXX_COMPILE_OPTIONS_SYSROOT "--sysroot=")

# sysroot location
# set(TARGET_SYSROOT /path/to/sysroots/cortexa7-vfp-neon-telechips-linux-gnueabi)
# compiler/linker flags
# set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --sysroot=${TARGET_SYSROOT}" CACHE INTERNAL "" FORCE)
# set(CMAKE_C_LINK_FLAGS "${CMAKE_C_LINK_FLAGS} --sysroot=${TARGET_SYSROOT}" CACHE INTERNAL "" FORCE)
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --sysroot=${TARGET_SYSROOT}" CACHE INTERNAL "" FORCE)
# set(CMAKE_CXX_LINK_FLAGS "${CMAKE_CXX_LINK_FLAGS} --sysroot=${TARGET_SYSROOT}" CACHE INTERNAL "" FORCE)