#!/bin/bash
# common.sh - helper functions used by every run_labN.sh script
# Shows each command with a real prompt (user@host:dir$), runs it, and saves
# everything that appears on the screen to a log file as well.

LOG="${LOG:-output.txt}"

prompt() {
  local dir="${PWD/#$HOME/~}"
  printf '\033[1;32m%s@%s\033[0m:\033[1;34m%s\033[0m$ ' "$(whoami)" "$(hostname)" "$dir"
}

# run "command" : print the prompt + command, run it, keep output in the log
run() {
  prompt; echo "$1"
  echo "$(whoami)@$(hostname):${PWD/#$HOME/~}\$ $1" >> "$LOG"
  bash -c "$1" 2>&1 | tee -a "$LOG"
}

# show_file file : print a source file (cat) the same way
show_file() {
  run "cat $1"
}

# step "title" : wait for Enter, clear the screen and print a header
step() {
  echo
  read -r -p ">>> Take a screenshot if needed, then press Enter to continue..." _
  clear
  echo "==================================================================="
  echo "  $1"
  echo "==================================================================="
  printf '\n===== %s =====\n' "$1" >> "$LOG"
}

# first header (no pause before it)
start() {
  clear
  : > "$LOG"
  echo "==================================================================="
  echo "  $1"
  echo "==================================================================="
  printf '===== %s =====\n' "$1" >> "$LOG"
}

finish() {
  echo
  echo "Finished. Everything shown above was also saved to: $PWD/$LOG"
}
