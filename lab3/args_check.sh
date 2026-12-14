#!/bin/bash
# args_check.sh - checks whether the file given as the first argument exists
if [ -z "$1" ]; then
    echo "Usage: $0 <filename>"
    exit 1
fi

FILE="$1"
if [ -f "$FILE" ]; then
    echo "Found: $FILE"
    LINES=$(wc -l < "$FILE")
    echo "Number of lines: $LINES"
else
    echo "Not found: $FILE"
    touch "$FILE"
    echo "Created an empty file: $FILE"
fi
