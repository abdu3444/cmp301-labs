#!/bin/bash
# Lab 7 - remaining steps (Task 2 to Task 5), run after the first three steps
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
cd ~/os-lab7 || exit 1
LOG="$HOME/os-lab7/lab7_part2_output.txt"

start "LAB 7 - Task 2: CPU usage of the busy-waiting processes (ps while bounded_buffer runs)"
run "grep -n 'define ITEMS' bounded_buffer_50.c"
run "./bounded_buffer > /dev/null & sleep 4; ps -eo pid,ppid,pcpu,stat,comm --sort=-pcpu | head -n 5; wait"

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
