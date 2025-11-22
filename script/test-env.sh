#!/bin/bash

DATE_TIME_ISO=$(date +"%Y-%m-%dT%H:%M:%S%:z")

export AC_SERVER_PORT="8080"
export AC_DATA_DIR="/tmp/advserver"
export AC_START_DATE=$DATE_TIME_ISO
