#!/usr/bin/env bash

script_dir=$(dirname "$0")
source $script_dir/common.sh

function print_usage {
    echo "usage: $0 <build-directory>" >&2
}

if [[ $# != 1 ]] ; then
    print_usage
    exit 23
fi

build_directory=$1

ctest --test-dir $build_directory -T test
exit_if_last_result_not_zero

ctest --test-dir $build_directory -T coverage
exit_if_last_result_not_zero

exit 0