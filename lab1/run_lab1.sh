#!/bin/bash
# Lab 1 - runs the Common Commands Reference (LAB01 Work) and the homework (HW1)
KIT="$(cd "$(dirname "$0")/.." && pwd)"
source "$KIT/common.sh"
mkdir -p ~/os-lab1 && cd ~/os-lab1 || exit 1
LOG="$HOME/os-lab1/lab1_output.txt"

start "LAB01 WORK - Common Commands Reference (part 1)"
run "whoami"
run "pwd"
run "ls -la ~"
run "cd ~ && pwd"
run "mkdir -p lab1/notes && ls -R lab1"
run "touch notes.txt && ls -l notes.txt"
run "echo 'Hello OS' > file.txt && cp file.txt backup.txt && ls -l file.txt backup.txt"
run "mv backup.txt new.txt && ls -l new.txt"

step "LAB01 WORK - Common Commands Reference (part 2)"
run "cat file.txt"
run "rm new.txt && ls"
run "mkdir old_folder && rmdir old_folder && ls"
run "echo \"Hello OS\""
run "find . -name \"*.txt\""
run "man ls | head -n 15"
run "seq 1 200 > bigfile.log && less -FX bigfile.log | head -n 5"

step "LAB01 WORK - Common Commands Reference (part 3)"
echo "(history only works in an interactive shell, so the last commands are listed with fc)"
run "cd - >/dev/null 2>&1; cd ~/os-lab1 && pwd"
run "sudo -n true 2>/dev/null && echo 'sudo works' || echo 'sudo needs a password (run: sudo apt update)'"
echo
echo "Now type these two commands yourself in this terminal and take a screenshot:"
echo "   history | tail -n 10"
echo "   clear"
echo "   sudo apt update"

step "HW1 - Task 1: whoami, pwd, date"
cd ~
run "whoami"
run "pwd"
run "date"

step "HW1 - Tasks 2, 3 and 4"
run "mkdir -p ~/os-lab1/notes ~/os-lab1/scripts"
run "cd ~/os-lab1/notes && touch todo.txt ideas.txt readme.txt && mv readme.txt README.txt && ls"
run "cp ~/os-lab1/notes/todo.txt ~/os-lab1/scripts/"
run "ls -la ~/os-lab1"
run "ls -la ~/os-lab1/notes ~/os-lab1/scripts"

step "HW1 - Task 5: two ls options from man ls"
run "man ls | grep -A2 -E '^ +-S|^ +-t' | head -n 8"
run "ls -lS ~/os-lab1/notes"
run "ls -lt ~/os-lab1/notes"
finish
