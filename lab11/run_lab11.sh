#!/bin/bash
# Lab 11 - CPU scheduling: FCFS, SJF and priority (Homework)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab11 && cp "$KIT"/lab11/*.c "$KIT"/lab11/*.h ~/os-lab11/ && cd ~/os-lab11 || exit 1
LOG="$HOME/os-lab11/lab11_output.txt"

start "LAB 11 - Homework 1: textbook job set P1(0,8) P2(1,4) P3(2,9) P4(3,5)"
run "grep -A6 'TEXTBOOK)' jobs.h"
run "gcc -Wall -DTEXTBOOK -o fcfs_tb fcfs.c && ./fcfs_tb"

step "LAB 11 - Homework 1: textbook job set with SJF"
run "gcc -Wall -DTEXTBOOK -o sjf_tb sjf.c && ./sjf_tb"

step "LAB 11 - Homework 2: priority.c (copy of sjf.c, smallest prio first)"
run "diff sjf.c priority.c"

step "LAB 11 - Homework 2: lab job set, priority vs FCFS vs SJF"
run "gcc -Wall -o priority priority.c && ./priority"
run "gcc -Wall -o fcfs fcfs.c && ./fcfs | tail -1"
run "gcc -Wall -o sjf sjf.c && ./sjf | tail -1"

step "LAB 11 - Homework 3: Part D convoy effect (all three jobs arrive at 0)"
run "gcc -Wall -DCONVOY -o fcfs_convoy fcfs.c && ./fcfs_convoy"
run "gcc -Wall -DCONVOY_SWAP -o fcfs_swap fcfs.c && ./fcfs_swap | tail -1"
run "gcc -Wall -DCONVOY -o sjf_convoy sjf.c && ./sjf_convoy | tail -1"
finish
