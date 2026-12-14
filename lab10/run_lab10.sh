#!/bin/bash
# Lab 10 - monitors and condition variables (Lab + Homework)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab10 && cp "$KIT"/lab10/*.c ~/os-lab10/ && cd ~/os-lab10 || exit 1
LOG="$HOME/os-lab10/lab10_output.txt"
for f in *.c; do gcc -Wall -pthread "$f" -o "${f%.c}"; done

start "LAB 10 - Part B (B1): printer_pool, 2 printers, 4 jobs"
run "time ./printer_pool"

step "LAB 10 - Part B (B2): sleep(2) inside acquire()"
run "time ./printer_pool_b2"

step "LAB 10 - Part C: CAPACITY 1, signal vs broadcast"
run "./printer_pool_cap1_broadcast"
run "./printer_pool_cap1_signal"
run "for i in 1 2 3; do ./printer_pool_cap1_broadcast | grep -c waits; done"
run "for i in 1 2 3; do ./printer_pool_cap1_signal | grep -c waits; done"

step "LAB 10 - Homework 1 + 2: 3 printers, 7 jobs, peak-active counter"
run "time ./printer_pool_hw"

step "LAB 10 - Homework 3: shutdown flag"
run "./printer_pool_shutdown"
finish
