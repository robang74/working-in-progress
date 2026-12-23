#!/bin/sh
#
# https://github.com/robang74/uchaosys
#
# For testing w/ https://unkernel.dev
#
grep -qw base /etc/profile && \
nc=--no-check-certificate # base hasn't TLS/SSL support
wget $nc https://raw.githubusercontent.com/robang74/\
working-in-progress/refs/heads/main/uchaosys.qemu/\
umkaos-rngtest-wasm.tgz -O-| tar xz && \
./umkaos 30 | ./rngtest stdin64 -tlshow 256M
