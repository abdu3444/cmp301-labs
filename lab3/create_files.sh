#!/bin/bash
for i in 1 2 3 4 5; do
    touch "file_$i.txt"
    echo "Created file_$i.txt"
done
echo "Done. Files created:"
ls file_*.txt
