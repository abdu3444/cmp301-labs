#!/bin/bash
# make_reports.sh - creates report_1.txt ... report_5.txt with a for loop
for N in 1 2 3 4 5; do
    echo "Report number $N" > "report_$N.txt"
    echo "Created report_$N.txt"
done
