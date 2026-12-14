#!/bin/bash
# Lab 8 - race conditions, mutex locks and semaphores (Lab + Homework)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab8 && cp "$KIT"/lab8/*.c ~/os-lab8/ && cd ~/os-lab8 || exit 1
LOG="$HOME/os-lab8/lab8_output.txt"
for f in *.c; do gcc -Wall -pthread "$f" -o "${f%.c}"; done      # no -O2
gcc -Wall -pthread -DNO_LOCK bank.c -o bank_nolock

start "LAB 8 - Part A (A1): race condition, 3 runs"
run "./race"
run "./race"
run "./race"

step "LAB 8 - Part B (B1): mutex_fix"
run "./mutex_fix"
run "./mutex_fix"

step "LAB 8 - Part C (C1): sem_mutex with start value 1 and 0"
run "./sem_mutex"
run "grep -n sem_init sem_mutex_zero.c"
run "timeout 5 ./sem_mutex_zero; echo \"exit status: \$?\""

step "LAB 8 - Part C.2: sem_order"
run "./sem_order"

step "LAB 8 - Part D (D1): deadlock (stopped after 5 s)"
run "timeout 5 ./deadlock; echo \"exit status: \$?\""

step "LAB 8 - Homework 1: deadlock fixed"
run "diff deadlock.c deadlock_fixed.c"
run "./deadlock_fixed"

step "LAB 8 - Homework 2: bank account without and with a mutex"
run "./bank_nolock"
run "./bank_nolock"
run "./bank_nolock"
run "./bank"
run "./bank"
finish
