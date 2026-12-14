#!/bin/bash
# Lab 4 - fork(), exec(), wait() (Lab-4 Submission + Lab-4 Homework Submission)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab4 && cp "$KIT"/lab4/*.c ~/os-lab4/ && cd ~/os-lab4 || exit 1
LOG="$HOME/os-lab4/lab4_output.txt"

start "LAB 4 - wait_demo.c (Homework Task 1: exit code 7)"
show_file wait_demo.c
run "gcc -Wall -o wait_demo wait_demo.c && ./wait_demo"

step "LAB 4 - Homework Task 2: exit(42)"
run "diff wait_demo.c wait_demo_42.c"
run "gcc -Wall -o wait_demo_42 wait_demo_42.c && ./wait_demo_42"

step "LAB 4 - exec_ls.c (Homework Task 3)"
show_file exec_ls.c
run "gcc -Wall -o exec_ls exec_ls.c && ./exec_ls"

step "LAB 4 - Homework Task 3: strace -f -e trace=execve ./exec_ls"
run "strace -f -e trace=execve ./exec_ls 2>&1 | grep execve"

step "LAB 4 - fork_exec_wait.c (Homework Task 4)"
show_file fork_exec_wait.c
run "gcc -Wall -o fork_exec_wait fork_exec_wait.c && ./fork_exec_wait"

step "LAB 4 - Homework Task 4: child runs whoami"
run "diff fork_exec_wait.c fork_exec_wait_whoami.c"
run "gcc -Wall -o fork_exec_wait_whoami fork_exec_wait_whoami.c && ./fork_exec_wait_whoami"
finish
