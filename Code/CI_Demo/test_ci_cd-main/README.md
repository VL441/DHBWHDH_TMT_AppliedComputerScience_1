<p style="text-align: center;">

<img src="https://upload.wikimedia.org/wikipedia/commons/e/e3/Jenkins_logo_with_title.svg" height="25">
<img src="https://upload.wikimedia.org/wikipedia/commons/1/1e/Docker_Logo.png" height="25">
<img src="https://cmake.org/wp-content/uploads/2023/08/CMake-Logo.svg" height="25">
<img src="https://raw.githubusercontent.com/isocpp/logos/refs/heads/master/cpp_logo.svg" height="25">
<img src="https://www.qt.io/hs-fs/hubfs/Qt-logo-neon_900px.png" height="25">

</p>

# Jenkins build pipeline template for C++ project

>[Features](#features)\
>[Jenkins pipeline overview](#jenkins-pipeline-overview)\
>[Setup](#setup)\
>[Usage](#usage)\
>[Todo](#todo)\
>[Credits](#credits)

## Features

- CMake-based Qt6/C++17 project
- Semantic Versioning (version.txt)
- Cross-compilation (x64 Linux and Windows via MinGW-w64), multi-configurations (debug and release) builds
- Static analysis and runtime memory check
- Unit and functional testing
- Dockerized builds
- Git pre-commit hook
- GitHub hook build triggers (via [smee.io][smee])
- Desktop notifications (just use [CatLight][catlight])

## Jenkins pipeline overview
	
1. Buildsystem generation (CMake)
2. Static code analysis (Cppcheck)
3. Build (g++)
4. Sanity check (Valgrind's memcheck)
5. Unit tests and coverage (CTest)
6. Functional tests (Robot Framework)
7. Artifacts packaging

<img src="pipeline.png">

## Setup

*All commands/scripts must be run from repository's root directory.*

### Requirements

- Linux
- Jenkins
- Docker (optional, for dockerized builds)
- g++, CMake
- MinGW-w64 + runtime environment for gcc and Wine64
- Cppcheck, Valgrind, Clang-Tidy (for analysis)
- Python3, pip and venv module (for Robot Framework)

*See ```docker/Dockerfile``` for a complete list of required packages (Debian-based distros).*

### Jenkins plugins used

- [Git][jenkins_git]
- [Build Name and Description Setter][jenkins_build_name]
- [Robot Framework][jenkins_robot]
- [Workspace Cleanup][jenkins_clean]
- [Multibranch Scan Webhook Trigger][jenkins_webhook]
- [CatLight Notification][jenkins_catlight]

### Docker setup

- Build (builds Qt from sources and setups build environment):

```
$ docker build --progress=plain -t tarikbelabbas/jenkins_agent -f docker/Dockerfile .
```

- Test (interactive shell):

```
$ docker run -it --mount type=bind,source=${PWD},target=/home/jenkins/test_ci_cd --rm tarikbelabbas/jenkins_agent bash
```

- Cleanup:

```
$ docker system prune -a -f
$ docker builder prune
```

## Usage

### Pipeline script (for manual builds)

- Linux build:

```
$ scripts/pipeline.sh --platform linux --build-type debug --qt-target-path /home/jenkins/qt_install_linux/ all
```

- Windows (cross-compilation) build:

```
$ scripts/pipeline.sh --platform windows --build-type debug --qt-target-path /home/jenkins/qt_install_windows/ --qt-host-path /home/jenkins/qt_install_linux/ all
```

### Other scripts

- Install Git pre-commit hook:

```
$ scripts/install_pre_commit_hook.sh
```

- Transfer GitHub webhooks via smee to local Jenkins (port 8080):

```
$ scripts/smee.sh <smee-id>
```

## Todo

- [ ] update-binfmts not working
- [ ] windows dynamic linking/library search path/windeployqt shenanigans
- [ ] max warning + warnings as error
- [ ] use clang
- [ ] other static analyzers: clang-tidy, clazy (qt-oriented analyzer)
- [ ] code formatting: clang-format, cpplint
- [ ] dependency (like catch2) management via conan?
- [ ] separate debug symbols? (+ generate symbols in release too)
- [ ] JCasC (Jenkins Configuration as Code)?
- [ ] git checkout only once (for both debug and release)
- [ ] track and monitor build times
- [ ] check if plugins exists (robot, etc.) before using them in jenkins pipeline?
- [ ] performance analysis and tracking
- [ ] refactor scripts/install.sh into a --install pipeline option
- [ ] add port argument to smee script
- [ ] c++ 20/23

## Credits

- [Robot Framework real world example in C / C++][robot] sample project by Paran Lee (Apache-2.0 license)
- [GitVersion][versioning] CMake script for getting version from git by Amin Khozaei (no license)
- [cmake toolchain file for mingw-w64 x86_64 builds on Ubuntu][toolchain] by Peter Spackman (no license)

[smee]: https://smee.io
[catlight]: https://catlight.io

[jenkins_git]: https://plugins.jenkins.io/git
[jenkins_build_name]: https://plugins.jenkins.io/build-name-setter
[jenkins_robot]: https://plugins.jenkins.io/robot
[jenkins_clean]: https://plugins.jenkins.io/ws-cleanup
[jenkins_webhook]: https://plugins.jenkins.io/multibranch-scan-webhook-trigger
[jenkins_catlight]: https://plugins.jenkins.io/catlight

[robot]: https://github.com/paranlee/robotframework-c-cpp-demo/
[versioning]: https://dev.to/khozaei/automating-semver-with-git-and-cmake-2hji
[toolchain]: https://gist.github.com/peterspackman/8cf73f7f12ba270aa8192d6911972fe8