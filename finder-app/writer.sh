#!/bin/sh

# Check that both arguments were provided
if [ $# -lt 2 ]; then
    echo "Error: Two arguments are required: <writefile> <writestr>"
    exit 1
fi

writefile="$1"
writestr="$2"

# Extract the directory path and create it if it does not exist
writedir=$(dirname "$writefile")
if ! mkdir -p "$writedir"; then
    echo "Error: Failed to create directory '$writedir'."
    exit 1
fi

# Write writestr to writefile, overwriting if it already exists
if ! printf "%s\n" "$writestr" > "$writefile"; then
    echo "Error: Failed to write to file '$writefile'."
    exit 1
fi
