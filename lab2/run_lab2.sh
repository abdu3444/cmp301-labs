#!/bin/bash
# Lab 2 - system calls with C and strace (Lab02 Work + HW02)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab2 && cp "$KIT"/lab2/*.c ~/os-lab2/ && cd ~/os-lab2 || exit 1
LOG="$HOME/os-lab2/lab2_output.txt"

start "LAB02 WORK - Part A/B: hello.c with gcc"
run "gcc --version | head -n 1"
show_file hello.c
run "gcc -Wall -o hello hello.c && ./hello"

step "LAB02 WORK - Part C: man pages"
run "man 2 write | head -n 20"
run "man 3 printf | head -n 12"
run "man -k copy | head -n 8"

step "LAB02 WORK / HW02 Task 1: write_demo.c"
show_file write_demo.c
run "gcc -Wall -o write_demo write_demo.c && ./write_demo"

step "HW02 Task 2: strace ./write_demo (the write line)"
run "strace ./write_demo 2>&1 | tail -n 8"
run "strace ./write_demo 2>&1 | grep '^write'"

step "HW02 Task 3: readfile.c + strace"
run "echo \"OS lab 2\" > data.txt"
show_file readfile.c
run "gcc -Wall -o readfile readfile.c && ./readfile"
run "strace -e trace=openat,read,close ./readfile 2>&1 | grep -A3 data.txt"

step "HW02 Task 4: forkdemo.c + strace -f"
show_file forkdemo.c
run "gcc -Wall -o forkdemo forkdemo.c && ./forkdemo"
run "strace -f ./forkdemo 2>&1 | grep -E 'clone|fork|write|exit_group'"
finish
