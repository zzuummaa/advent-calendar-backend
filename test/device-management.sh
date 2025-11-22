#!/bin/bash

ROOT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )/..

source $ROOT_DIR/script/test-utils.sh

server_start
echo "server_pid=$server_pid"

echo "============== Create user-1 ==========================="
curl -v -H "X-Device-Id: user-1" http://localhost:8080/daily/current
echo

echo "============== Claim daily content user-1 =============="
curl -v -X POST -H "X-Device-Id: user-1" http://localhost:8080/daily/claim

server_stop "$server_pid"
