#!/bin/bash
# Lab 6 - two-way pipes, FIFOs and shared memory (Lab 6 Submission + Homework)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab6 && cp "$KIT"/lab6/*.c ~/os-lab6/ && cd ~/os-lab6 || exit 1
LOG="$HOME/os-lab6/lab6_output.txt"
for f in *.c; do gcc -Wall -o "${f%.c}" "$f" -lrt; done
rm -f /tmp/os_lab6_fifo

start "LAB 6 - two_way (squares)"
run "./two_way"

step "LAB 6 - Homework Task 1: two_way_cube (cubes)"
run "diff two_way.c two_way_cube.c"
run "./two_way_cube"

step "LAB 6 - FIFO: reader + writer"
run "./fifo_reader & sleep 1; ls -l /tmp/os_lab6_fifo; ./fifo_writer; wait"

step "LAB 6 - Homework Task 2: FIFO with echo from bash"
run "./fifo_reader & sleep 1; ls -l /tmp/os_lab6_fifo; echo \"hello from bash\" > /tmp/os_lab6_fifo; wait"

step "LAB 6 - Homework Task 3: shared memory producer / consumer"
run "./shm_producer"
run "ls -l /dev/shm"
run "./shm_consumer"
run "ls -l /dev/shm"
run "./shm_consumer"
finish
