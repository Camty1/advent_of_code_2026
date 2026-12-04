#!/bin/bash

DIR=$(date +%d)
mkdir $DIR
cd $DIR
ln -s ../Makefile Makefile
cd ..
touch "./${DIR}/sol.cc"
