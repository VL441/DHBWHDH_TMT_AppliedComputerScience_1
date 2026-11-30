#!/usr/bin/env bash

# optional environment variables:
#     BUILD_NUMBER
#     CMAKE_PREFIX_PATH (qt-install-path/6.7.2/gcc_64 on host system, /home/jenkins/install_<platform>/ in docker), overriden by --qt-target-path option

################################################################################
# Initialization
################################################################################

# set -x
set -u # checks that variables are initialized before being used
# set -o errexit # exits when a command doesn't return 0

script_dir=$(dirname "$0")
source $script_dir/pipeline/common.sh

declare -a valid_platforms=("linux" "windows")
declare -a valid_build_types=("debug" "release")
declare -a steps=("configure" "analyze" "build" "sanity" "test_units" "test_robot" "package")
# ${array[configure]} # value
# ${!array[@]} # all keys
# ${array[@]} # all values

# Create steps enum (is that really a good idea?)
enum_declaration="{"
for step in "${steps[@]}" ; do
    upper=${step^^}
    step_enum_name=STEPS_$upper
    enum_declaration+="$step_enum_name, "
done
enum_declaration+="STEPS_COUNT }"

declare_enum $enum_declaration
# declare_enum { STEPS_CONFIGURE, STEPS_ANALYZE, STEPS_BUILD, STEPS_SANITY, STEPS_TEST_UNITS, STEPS_TEST_ROBOT, STEPS_PACKAGE, STEPS_COUNT }

toolchains_directory="cmake/toolchains"

################################################################################
# Parse options/arguments
################################################################################

function print_usage {
    joined_steps=$(join_array , "${steps[@]}")
    joined_platforms=$(join_array , "${valid_platforms[@]}")
    joined_build_types=$(join_array , "${valid_build_types[@]}")
    
    echo "usage: $0 -p | --platform <platform> -b | --build-type <type> -t | --qt-target-path <path> [-h | --qt-host-path <path>] [-c | --clean] <comma-separated-steps>
steps: $joined_steps,all
available platforms: $joined_platforms
available build types: $joined_build_types\
" >&2 # redirect stdout to stderr
}

# Parse options using getopt
# use "$@" to let command-line parameters expand to separate words
options=$(getopt -n "pipeline" -a --options "p:,b:,h:,t:,c" --longoptions "platform:,build-type:,qt-target-path:,qt-host-path:,clean" -- "$@")

valid_arguments=$# # the count of arguments that are in short or long options
if [[ $? != 0 ]] || [[ $valid_arguments == 0 ]] ; then
    print_error "invalid arguments"
    print_usage
    exit 23
fi

eval set -- "$options"
unset options

declare -A pipeline_steps
for i in $(seq 0 $(($STEPS_COUNT-1)) ); do
    pipeline_steps[$i]=false
done

platform=""
build_type=""
qt_host_path=""
qt_target_path=""
clean=false

# Read options
while true ; do
    case "$1" in
        "-p"|"--platform") platform=$2 ; shift 2 ; continue ;;
        "-b"|"--build-type") build_type=$2 ; shift 2 ; continue ;;
        "-h"|"--qt-host-path") qt_host_path=$2 ; shift 2 ; continue ;;
        "-t"|"--qt-target-path") qt_target_path=$2 ; shift 2 ; continue ;;
        "-c"|"--clean") clean=true ; shift ; continue ;;
        "--")
            shift
            break
        ;;
        *)
            print_error "unexpected option: $1"
            print_usage
            exit 23
        ;;
    esac
done

# Check options
if [[ ! "${valid_platforms[@]}" =~ $platform ]]; then
    print_error "invalid platform: $platform"
    print_usage
    exit 23
fi

if [[ ! "${valid_build_types[@]}" =~ $build_type ]]; then
    print_error "invalid build type: $build_type"
    print_usage
    exit 23
fi

cross_compiling=false
if [[ $platform != "linux" ]] ; then
    cross_compiling=true
fi

# echo "remaining arguments: count = $#, value = $@"
# if [[ $# == 0 ]] ; then
#     print_error "no step specified"
#     print_usage
#     exit 23
# fi
# for arg in "$@" ; do
# for arg ; do # same as above but shorter
#     echo "--> '$arg'"
# done

# Read steps
IFS=',' ; read -ra list <<< "$@" ; unset IFS
for value in "${list[@]}"; do
    if [[ $value == "all" ]] ; then
        for key in "${!pipeline_steps[@]}"; do
            pipeline_steps[$key]=true
        done
    elif [[ ! "${steps[@]}" =~ $value ]]; then
        print_error "unexpected step $value"
        print_usage
        exit 23
    else
        upper=${value^^}
        step_enum_name=STEPS_$upper
        step_value=${!step_enum_name}
        pipeline_steps[$step_value]=true
    fi
done

################################################################################
# Prepare pipeline params
################################################################################

# BUILD_NUMBER is an optional environment variable (only set by jenkins), set it if not already
if ! env | grep -q '^BUILD_NUMBER=' ; then
   export BUILD_NUMBER=0
fi

version=$(cat version.txt | xargs)
project_name=$(basename "$PWD")

build_directory="builds/build_${platform}_${build_type}"

################################################################################
# Run pipeline steps
################################################################################

print_success "+ pipeline params: project_name=$project_name, build_type=$build_type, platform=$platform, BUILD_NUMBER=$BUILD_NUMBER, version=$version, qt_host_path=$qt_host_path, qt_target_path=$qt_target_path"

function do_clean {
#     cmake --build "$build_directory" --target clean
    rm -rf "$build_directory"
}

# Clean
if $clean ; then
    do_clean
fi

function step_configure {
    # Check configure arguments only in configure case
    if ! env | grep -q '^CMAKE_PREFIX_PATH=' ; then
        if [[ -z $qt_target_path ]] ; then
            print_error "CMAKE_PREFIX_PATH environment variable must be set or --qt-target-path option used"
            exit 23
        else
            export CMAKE_PREFIX_PATH=$qt_target_path
        fi
    fi

    if $cross_compiling && [[ -z $qt_host_path ]] ; then
        print_error "unspecified qt host path (required for cross-compilation)"
        print_usage
        exit 23
    fi
    
    # Prepare cmake arguments
    toolchain_file="$toolchains_directory/$platform.cmake"
    cmake_arguments="-DCMAKE_BUILD_TYPE=$build_type -DCMAKE_TOOLCHAIN_FILE=$toolchain_file" # -DCMAKE_INSTALL_PREFIX=/home/jenkins/project/install"
    if [[ ! -z $qt_host_path ]] ; then
        cmake_arguments+=" -DQT_HOST_PATH=$qt_host_path"
    fi
    
    scripts/pipeline/configure.sh $build_directory $cmake_arguments
}

function step_analyze {
    scripts/pipeline/analyze.sh src/ tests/unit_tests/
}

function step_build {
    scripts/pipeline/build.sh $build_directory
}

function step_sanity {
    scripts/pipeline/test_sanity.sh $executable_path hello world
}

function step_test_units {
    scripts/pipeline/test_units.sh $build_directory
}

function step_test_robot {
    scripts/pipeline/test_robot.sh $executable_path tests/robot/tests.robot
}

function step_package {
    scripts/pipeline/package.sh $executable_path tests/robot/output/ ${project_name}_v${version}-build.${BUILD_NUMBER}_${platform}_${build_type}
}

executable_name=""
executable_path=""

# Iterate on and run steps
for step_index in $(seq 0 $(($STEPS_COUNT-1)) ); do
    if ${pipeline_steps[$step_index]} ; then
        step_name=${steps[$step_index]}
        step_function_name="step_$step_name"
        
        # No valgrind for windows executables
        if [[ $step_index == $STEPS_SANITY && $platform != "linux" ]] ; then
            continue
        fi
        
        # Retrieve generated executable name (if not already) for any post build step
        if [[ -z $executable_name && $step_index > $STEPS_BUILD ]] ; then
            executable_name=$(cat ${build_directory}/output_exe_name.txt | xargs)
            executable_path="${build_directory}/${executable_name}"
        fi
        
        print_info "+ running pipeline step '$step_name'"
        $step_function_name
        exit_if_last_result_not_zero
    fi
done

print_success "+ pipeline successful"

exit 0