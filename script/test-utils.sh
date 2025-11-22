#!/bin/bash

DATE_ISO_APP="date +\"%Y-%m-%dT%H:%M:%S%:z\""
SERVER_APP=$ROOT_DIR/cmake-build-debug/src/advserver

server_wait () {
	while ! netstat -tna | grep 'LISTEN\>' | grep -q ':NNNN\>'; do
    sleep 10 # time in seconds, tune it as needed
  done
}

server_start () {
	NE_START_DATE=$DATE_ISO_APP $SERVER_APP &
	server_pid=$!
	echo "server_start: pid=$server_pid"
}

server_stop () {
	echo "server_stop: kill by pid=$1"
	kill $1
}
