#!/bin/bash
set -eux

HERE=$(cd $(dirname $0) && pwd)
REPO_DIR=$(dirname $HERE)

SRC_DIR=$REPO_DIR
BUILD_DIR=$REPO_DIR/.build
INSTALL_DIR=$REPO_DIR/.install

cmake -S $SRC_DIR -B $BUILD_DIR
cmake --build $BUILD_DIR
cmake --install $BUILD_DIR --prefix $INSTALL_DIR
