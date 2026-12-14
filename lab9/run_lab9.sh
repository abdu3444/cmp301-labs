#!/bin/bash
# Lab 9 - producer-consumer and readers-writers with semaphores (Lab + Homework)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab9 && cp "$KIT"/lab9/*.c ~/os-lab9/ && cd ~/os-lab9 || exit 1
LOG="$HOME/os-lab9/lab9_output.txt"
for f in *.c; do gcc -Wall -pthread "$f" -o "${f%.c}"; done

start "LAB 9 - Part A (A1): pc_sem"
run "./pc_sem"

step "LAB 9 - Part A (A2): sleep moved to the producer"
run "./pc_sem_slow_producer"

step "LAB 9 - Part B: wrong order of sem_wait (stopped after 5 s)"
run "grep -n 'Part B' pc_sem_wrong_order.c"
run "timeout 5 ./pc_sem_wrong_order; echo \"exit status: \$?\""

step "LAB 9 - Part B (B1): correct order again"
run "./pc_sem | tail -n 3"

step "LAB 9 - Part C (C1, C2): readers-writers"
run "./rw"
run "time ./rw"

step "LAB 9 - Homework 1: N = 5, 10 items"
run "./pc_sem_n5"

step "LAB 9 - Homework 2: 5 readers"
run "./rw_5readers"
finish
