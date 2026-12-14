#!/bin/bash
FILE="data.txt"
if [ -f "$FILE" ]; then
    echo "$FILE exists."
else
    echo "$FILE not found. Creating it..."
    touch "$FILE"
fi
