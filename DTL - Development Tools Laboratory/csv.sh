#!/bin/bash

echo "Please enter the file name: (Make sure it is present in the current working directory)"
read file

[ -z "$file" ] && echo "Error: filename not entered." && exit 1
[ ! -f "$file" ] && echo "Error: file not found." && exit 1

output="${file%.csv}.vcf"

head -n 1 "$file" | read -r header

while IFS="," read -r name phone email; do
    echo "Lab Made-VCF Card"
    echo "Good Name:$name"
    echo "Phone No.:$phone"
    echo "Mail:$email"
    echo "\n"
done < "$file" >> "$output"
