#!/bin/sh

# Check that both arguments were provided
if [ $# -lt 2 ]; then
    echo "Error: Two arguments are required: <filesdir> <searchstr>"
    exit 1
fi

filesdir="$1"
searchstr="$2"

# Check that filesdir exists and is a directory
if [ ! -d "$filesdir" ]; then
    echo "Error: '$filesdir' is not a valid directory on the filesystem."
    exit 1
fi

# Count total files in filesdir and all subdirectories
num_files=$(find "$filesdir" -type f | wc -l)

# Count total matching lines across all files in filesdir and subdirectories
num_matching_lines=$(grep -r "$searchstr" "$filesdir" | wc -l)

echo "The number of files are ${num_files} and the number of matching lines are ${num_matching_lines}"
