#!/bin/bash
# Lab 5 - more fork/exec/wait and a first look at IPC (Lab 5 Submission + Homework)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab5 && cp "$KIT"/lab5/*.c ~/os-lab5/ && cd ~/os-lab5 || exit 1
LOG="$HOME/os-lab5/lab5_output.txt"
for f in *.c; do gcc -Wall -o "${f%.c}" "$f" -lrt; done

start "LAB 5 - Task 1: multi_wait (N = 3)"
run "./multi_wait"

step "LAB 5 - Task 1: multi_wait with N = 5"
run "grep -n 'define N' multi_wait_n5.c"
run "./multi_wait_n5"

step "LAB 5 - Task 2: zombie (ps shows STAT Z)"
run "./zombie & sleep 2; ps -o pid,ppid,stat,cmd -C zombie; wait"

step "LAB 5 - Task 2: orphan (parent PID before and after)"
run "./orphan > orphan_out.txt; sleep 3; cat orphan_out.txt"
run "P=\$(grep 'now my parent' orphan_out.txt | grep -o '[0-9]*\$'); ps -p \$P -o pid,cmd"

step "LAB 5 - Task 3: nohang (child sleeps 3 s, then 6 s)"
run "./nohang"
run "./nohang_6"

step "LAB 5 - Task 4: mini_shell (type the commands yourself)"
echo "Type these lines one by one, then 'exit':"
echo "   ls -l /tmp"
echo "   echo hello world"
echo "   date"
echo "   whoami"
echo "   notacommand"
echo "   cd /tmp"
echo "   exit"
echo
./mini_shell
echo "(mini_shell session finished)" >> "$LOG"

step "LAB 5 - copy_demo and pipe_demo"
run "./copy_demo"
run "./pipe_demo"

step "LAB 5 - Task 6: pipe_ls_wc and cat /etc/passwd | wc -l"
run "./pipe_ls_wc"
run "ls | wc -l"
run "grep -n execlp pipe_cat_wc.c"
run "./pipe_cat_wc"
run "cat /etc/passwd | wc -l"

step "LAB 5 - Task 7: shm_demo with and without wait()"
run "./shm_demo"
run "for i in 1 2 3 4 5; do ./shm_demo_nowait; done"

step "LAB 5 - Task 8: prod_cons with ITEMS = 10 (sum must be 55)"
run "./prod_cons_10"

step "LAB 5 - Task 8: parent's close(fd[1]) removed (stopped after 8 s)"
run "timeout 8 ./prod_cons_noclose; echo \"exit status: \$?\""
finish
