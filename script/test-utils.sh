#!/bin/bash

BUILD_DIR=$ROOT_DIR/cmake-build-debug

SERVER_APP=$BUILD_DIR/src/advserver

source $ROOT_DIR/script/test-env.sh

server_data_dir_clear () {
	rm -rf "$AC_DATA_DIR/*.json"
}

server_wait () {
	sleep 0.5
	while ! netstat -tna | grep 'LISTEN\>' | grep -q ":$AC_SERVER_PORT\>"; do
    echo "server_wait: waiting for TCP $AC_SERVER_PORT listen"
    sleep 0.5 # time in seconds, tune it as needed
  done
}

server_start () {
	$SERVER_APP &
	server_pid=$!
	echo "server_start: pid=$server_pid"
}

server_stop () {
	echo "server_stop: kill by pid=$1"
	kill $1
}
