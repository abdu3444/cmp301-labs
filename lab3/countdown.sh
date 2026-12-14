#!/bin/bash
COUNT=5
while [ $COUNT -gt 0 ]; do
    echo "T-minus $COUNT"
    COUNT=$((COUNT - 1))
done
echo "Liftoff!"
