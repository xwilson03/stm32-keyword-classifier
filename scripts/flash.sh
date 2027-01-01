#!/bin/bash
set -eux

HERE=$(cd $(dirname $0) && pwd)
REPO_DIR=$(dirname $HERE)
BUILD_DIR=$REPO_DIR/.build

BINARY=$BUILD_DIR/core/main

openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $BINARY verify reset exit"
