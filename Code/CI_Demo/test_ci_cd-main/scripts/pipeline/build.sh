#!/usr/bin/env bash

script_dir=$(dirname "$0")
source $script_dir/common.sh

function print_usage {
    echo "usage: $0 <build-directory> [cmake-arguments]" >&2
}

if [[ $# == 0 ]] ; then
    print_usage
    exit 23
fi

build_directory=$1
cmake_arguments=${@:2}

cmake --build $build_directory --parallel $cmake_arguments # -v -- VERBOSE=1 # the -- before VERBOSE=1 passes the argument to the underlying make process
exit_if_last_result_not_zero

exit 0