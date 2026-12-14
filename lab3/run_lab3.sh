#!/bin/bash
# Lab 3 - shell scripting, I/O redirection, environment, /proc (Lab03 Work + HW03)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab3 && cp "$KIT"/lab3/*.sh "$KIT"/lab3/*.c ~/os-lab3/ && cd ~/os-lab3 || exit 1
rm -f ~/os-lab3/run_lab3.sh
LOG="$HOME/os-lab3/lab3_output.txt"
rm -f data.txt file_*.txt report_*.txt notes_test.txt

start "LAB03 WORK - Part A: greet.sh and check_file.sh"
show_file greet.sh
run "chmod +x greet.sh && ./greet.sh"
run "chmod +x check_file.sh && ./check_file.sh && ./check_file.sh"

step "LAB03 WORK - Part B: for and while loops"
run "chmod +x create_files.sh && ./create_files.sh"
run "chmod +x countdown.sh && ./countdown.sh"

step "LAB03 WORK - Part C: redirection and pipelines"
run "ls *.c 2>/dev/null | wc -l"
run "date >> activity.log && echo 'Ran ls' >> activity.log && cat activity.log"
run "ls /nonexistent /etc > ok.txt 2> err.txt; head -n 5 ok.txt; cat err.txt"
run "ls /etc | grep conf | sort | head -n 5"

step "LAB03 WORK - Part D: environment variables"
export MY_COURSE="CMP301"
run "echo \$PATH"
run "echo \$HOME"
run "echo \$MY_COURSE"
run "bash -c 'echo Child sees: \$MY_COURSE'"
show_file env_demo.c
run "gcc -Wall -o env_demo env_demo.c && ./env_demo"
run "strace -e trace=openat,read,write ./env_demo 2>&1 | tail -n 8"

step "HW03 Task 1: args_check.sh (run twice)"
show_file args_check.sh
run "chmod +x args_check.sh && ./args_check.sh notes_test.txt"
run "printf 'line 1\nline 2\nline 3\n' > notes_test.txt && ./args_check.sh notes_test.txt"

step "HW03 Task 2: for loop that creates report_1..5"
show_file make_reports.sh
run "chmod +x make_reports.sh && ./make_reports.sh"
run "cat report_3.txt"
run "ls report_*.txt | wc -l"

step "HW03 Task 3: stdout and stderr in different files"
run "ls /etc /nonexistent_path > out.txt 2> err.txt"
run "head -n 15 out.txt"
run "cat err.txt"

step "HW03 Task 4: STUDENT_ID and env_demo"
export STUDENT_ID="230408029"
run "echo \$STUDENT_ID"
run "./env_demo"

step "HW03 Task 5: /proc/\$\$/status"
run "grep -E '^(Name|Pid|VmRSS|Threads):' /proc/$$/status"

step "HW03 Task 6: proc_reader.c with /proc/self/cmdline"
show_file proc_reader.c
run "gcc -Wall -o proc_reader proc_reader.c && ./proc_reader first second third"
finish
