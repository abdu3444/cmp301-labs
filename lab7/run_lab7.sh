#!/bin/bash
# Lab 7 - producer-consumer mini-project with shared memory, and threads
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab7 && cp "$KIT"/lab7/*.c ~/os-lab7/ && cd ~/os-lab7 || exit 1
LOG="$HOME/os-lab7/lab7_output.txt"
for f in *.c; do gcc -Wall -o "${f%.c}" "$f" -lrt -pthread; done

start "LAB 7 - Task 1: bounded_buffer (BUFFER_SIZE 5, sum must be 55)"
run "./bounded_buffer"

step "LAB 7 - Task 1: BUFFER_SIZE = 2"
run "./bounded_buffer_size2 | head -n 8"

step "LAB 7 - Task 1: BUFFER_SIZE = 8"
run "./bounded_buffer_size8 | head -n 12"

step "LAB 7 - Task 2: ITEMS = 50 and top (CPU usage)"
run "./bounded_buffer_50 > /dev/null & sleep 3; top -b -n 1 | head -n 7 | tail -n 1; top -b -n 1 | grep bounded_buff; wait"

step "LAB 7 - Task 3: consumer stops at -1 (does not need ITEMS)"
run "./bounded_buffer_stop"

step "LAB 7 - Task 4: thread_hello (run 3 times) and with 6 threads"
run "./thread_hello"
run "./thread_hello"
run "./thread_hello"
run "./thread_hello_6"
run "./thread_hello_6"

step "LAB 7 - Task 5: copy_demo (Lab 5) vs thread_share"
run "./copy_demo"
run "./thread_share"
finish
