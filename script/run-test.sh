#!/bin/bash

ROOT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )/..

server_start
server_wait

$BUILD_DIR/test/apitest

server_stop "$server_pid"
