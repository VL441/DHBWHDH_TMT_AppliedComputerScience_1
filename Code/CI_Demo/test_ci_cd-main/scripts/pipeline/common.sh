#!/usr/bin/env bash

function exit_if_last_result_not_zero {
    local result=$?
#     echo "result is $result"
    if [ $result -ne 0 ] ; then
#         echo "result $result not zero, exiting"
        exit $result
#     else
#         echo "result zero, ok"
    fi
}

# usage: join_array , "${array[@]}"
function join_array {
    local IFS="$1"
    shift
    echo "$*"
    # return # must be a value between 0 and 255
}

# ansi escape codes
red='\033[0;31m'
green='\033[0;32m'
blue='\033[0;34m'
uncolored='\033[0m' # No Color

function print_error {
    echo -e "${red}${1}${uncolored}" >&2
}

function print_success {
    echo -e "${green}${1}${uncolored}"
}

function print_info {
    echo -e "${blue}${1}${uncolored}"
}

# DEBUG=1

function declare_enum {
#     shift
    local list=${@##*\{} # get string strip after {
    list=${list%\}*} # get string strip before }
    list=${list//,/} # delete commaa
#     ((DEBUG)) && echo $list
    local i=0
    for element in $list ; do
        eval "$element=$i"
        ((i++))
    done
}