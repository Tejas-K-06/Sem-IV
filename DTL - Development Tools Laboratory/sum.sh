#!/bin/bash

sum=0
count=0

echo "Enter numbers one by one. Press Ctrl+D when done:"

while read num; do
    # Check if input is a valid number (handles decimals and negatives)
    if [[ $num =~ ^-?[0-9]+(\.[0-9]+)?$ ]]; then
        sum=$(echo "$sum + $num" | bc)
        count=$((count + 1))
    else
        echo "Skipping invalid input: $num"
    fi
done

if [ $count -gt 0 ]; then
    echo "Sum: $sum"
    echo "Average: $(echo "scale=2; $sum / $count" | bc)"
else
    echo "No valid numbers entered."
fi

