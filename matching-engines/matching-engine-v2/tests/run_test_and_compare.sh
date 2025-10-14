#!/bin/bash

# Check if exactly 4 arguments are provided
if [ "$#" -ne 4 ]; then
    echo "Usage: $0 <executable> <input_file> <output_file> <golden_file>"
    exit 1
fi

executable="$1"
input_file="$2"
output_file="$3"
golden_file="$4"

# Check if executable exists and is executable
if [ ! -x "$executable" ]; then
    echo "Error: Executable '$executable' not found or not executable."
    exit 1
fi

# Check if input file exists
if [ ! -f "$input_file" ]; then
    echo "Error: Input file '$input_file' not found."
    exit 1
fi

# Run the executable with the input file and redirect output to the specified output file
echo "Running '$executable' with input '$input_file'..."
"$executable" < "$input_file" > "$output_file"

# Check if the executable ran successfully
if [ "$?" -ne 0 ]; then
    echo "Error: Executable '$executable' failed to run."
    exit 1
fi

echo "Output saved to '$output_file'."

# Compare the generated output file with the golden file
echo "Comparing '$output_file' with '$golden_file'..."
if diff -q "$output_file" "$golden_file" > /dev/null; then
    echo "Comparison result: Files are identical."
    exit 0
else
    echo "Comparison result: Files differ."
    diff "$output_file" "$golden_file"
    exit 1
fi