#!/bin/bash

echo "Enter the archive file name:"
read filename

# Check if user entered nothing
if [ -z "$filename" ]; then
    echo "Error: No filename entered."
    exit 1
fi

# Check if file exists
if [ ! -f "$filename" ]; then
    echo "Error: File '$filename' not found."
    exit 1
fi

# Extract based on file type
case "$filename" in
    *.zip)      unzip "$filename" ;;
    *.tar)      tar -xf "$filename" ;;
    *.tar.gz)   tar -xzf "$filename" ;;
    *.tar.bz2)  tar -xjf "$filename" ;;
    *.tar.xz)   tar -xJf "$filename" ;;
    *.gz)       gunzip "$filename" ;;
    *.bz2)      bunzip2 "$filename" ;;
    *.7z)       7z x "$filename" ;;
    *.rar)      unrar x "$filename" ;;
    *)          echo "Error: Unsupported file format." ; exit 1 ;;
esac

echo "Extraction successful!"
