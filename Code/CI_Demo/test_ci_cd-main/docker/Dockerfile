FROM jenkins/agent:latest-trixie-jdk17 AS builder

ARG QT_VERSION_MAJOR=6
ARG QT_VERSION_MINOR=10
ARG QT_VERSION_PATCH=0

# Add copies file at build time (duh)
ADD cmake/toolchains/windows.cmake /home/jenkins/

ENV QT_VERSION=$QT_VERSION_MAJOR.$QT_VERSION_MINOR.$QT_VERSION_PATCH
ENV QT_VERSION_MAJOR_MINOR=$QT_VERSION_MAJOR.$QT_VERSION_MINOR

USER root

RUN apt-get update && apt-get install -y \
        linux-headers-generic \
        # build tools
        build-essential cmake ninja-build \
        # build dependencies
        wget tar xz-utils  mingw-w64 \
        # qtdeclarative requires python
        python3 \
    && apt clean
#     update-alternatives --set x86_64-w64-mingw32-g++ /usr/bin/x86_64-w64-mingw32-g++-posix && \
#     update-alternatives --set x86_64-w64-mingw32-gcc /usr/bin/x86_64-w64-mingw32-gcc-posix

USER jenkins

RUN wget -q -O- "http://master.qt.io/archive/qt/$QT_VERSION_MAJOR_MINOR/$QT_VERSION/single/qt-everywhere-src-$QT_VERSION.tar.xz" | tar -xJv && mv qt-everywhere-src-$QT_VERSION qt-src

# -debug-and-release
ENV QT_CONFIGURE_OPTIONS="-opensource -confirm-license -nomake tests -nomake examples -no-opengl \
-skip qt3d \
-skip qtactiveqt \
-skip qtcharts \
-skip qtconnectivity \
-skip qtdatavis3d \
-skip qtdatavis3d \
-skip qtdoc \
-skip qtimageformats \
-skip qtlocation \
-skip qtlottie \
-skip qtmultimedia \
-skip qtnetworkauth \
-skip qtquick3d \
-skip qtgraphs \
-skip qtquick3dphysics \
-skip qtquicktimeline \
-skip qtremoteobjects \
-skip qtscxml \
-skip qtsensors \
-skip qtserialbus \
-skip qtserialport \
-skip qtspeech \
-skip qtsvg \
-skip qttranslations \
-skip qtvirtualkeyboard \
-skip qtwayland \
-skip qtwebchannel \
-skip qtwebengine \
-skip qtwebsockets \
-skip qtwebview \
-skip qthttpserver \
-skip qtmqtt \
-skip qtquickeffectmaker \
-skip qtinsighttracker \
-skip qtshadertools \
-skip qtcoap \
-skip qtgrpc"

ENV CONFIGURE_COMMAND="../qt-src/configure $QT_CONFIGURE_OPTIONS"
ENV BUILD_COMMAND="cmake --build . --parallel"
ENV INSTALL_COMMAND="cmake --install ."

RUN mkdir qt_build_linux qt_install_linux && \
    cd qt_build_linux && \
    $CONFIGURE_COMMAND -prefix ../qt_install_linux/ 2>&1 | tee ../qt_configure_output_linux.txt && \
    $BUILD_COMMAND 2>&1 | tee ../qt_build_output_linux.txt && \
    $INSTALL_COMMAND

RUN mkdir qt_build_windows qt_install_windows && \
    cd qt_build_windows && \
    $CONFIGURE_COMMAND -qt-host-path ../qt_install_linux/ -prefix ../qt_install_windows/ -xplatform win32-g++ -- -DCMAKE_TOOLCHAIN_FILE=../windows.cmake 2>&1 | tee ../qt_configure_output_windows.txt && \
    $BUILD_COMMAND 2>&1 | tee ../qt_build_output_windows.txt && \
    $INSTALL_COMMAND

RUN rm -rf qt-src qt_build_linux qt_build_windows

FROM jenkins/agent:latest-trixie-jdk17

USER root

RUN apt-get update && apt-get install -y \
        # build tools
        build-essential cmake ninja-build \
        # mingw + runtime dlls
        mingw-w64 gcc-mingw-w64-x86-64-win32-runtime \
        # wine required to run windows exe
        wine64 binfmt-support wine-binfmt \
        # analysis tools
        cppcheck valgrind clang-tidy \
        # robot framework requires python
        python3 python3-pip python3-venv \
    && apt clean \
    && update-binfmts --enable wine

USER jenkins

ENV WINEDEBUG="-all,err+module"
ENV WINEPATH="/usr/lib/gcc/x86_64-w64-mingw32/14-win32/"

RUN mkdir -p ~/.ssh/ && ssh-keyscan -t ed25519 github.com >> ~/.ssh/known_hosts

# COPY --from=builder /home/jenkins/qt_configure_output_linux.txt /home/jenkins/
# COPY --from=builder /home/jenkins/qt_build_output_linux.txt /home/jenkins/
# COPY --from=builder /home/jenkins/qt_configure_output_windows.txt /home/jenkins/
# COPY --from=builder /home/jenkins/qt_build_output_windows.txt /home/jenkins/

COPY --from=builder /home/jenkins/qt_install_linux /home/jenkins/qt_install_linux
COPY --from=builder /home/jenkins/qt_install_windows /home/jenkins/qt_install_windows

RUN rm -rf /tmp/*

CMD ["bash"] 