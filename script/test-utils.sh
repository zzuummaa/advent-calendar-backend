#!/bin/bash

SERVER_APP=$ROOT_DIR/cmake-build-debug/src/advserver

server_wait () {
	while ! netstat -tna | grep 'LISTEN\>' | grep -q ':NNNN\>'; do
    sleep 10 # time in seconds, tune it as needed
  done
}

server_start () {
	source $ROOT_DIR/script/test-env.sh
	$SERVER_APP &
	server_pid=$!
	echo "server_start: pid=$server_pid"
}

server_stop () {
	echo "server_stop: kill by pid=$1"
	kill $1
}
