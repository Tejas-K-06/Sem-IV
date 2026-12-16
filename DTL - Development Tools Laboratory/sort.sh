#!/bin/bash

echo "Enter your desired folder path:"
read folder

[ -z "$folder" ] && echo "Error: No folder name was entered." && exit 1

[ ! -d "$folder" ] && echo "Error: Folder is missing." && exit 1

find "$folder" -type f -exec du -sh {} \; | sort -h
