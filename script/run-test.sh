#!/bin/bash

ROOT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )/..

source $ROOT_DIR/script/test-utils.sh

echo "============== server ==========================="
server_start
server_wait
echo "============== server ==========================="
echo

echo "============== test ============================="
$BUILD_DIR/test/apitest
echo "============== test ============================="
echo

server_stop "$server_pid"
