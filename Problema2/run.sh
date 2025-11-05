#!/bin/bash

# This script is in Problema2/

# Navigate to the C source directory and compile
echo "Compiling C code..."
(cd c_src && make)

# Tidy go module
echo "Tidying Go module..."
(cd go_src && go mod tidy)


# Run the C and Go programs and save their output
echo "Running C and Go programs and measuring time..."
echo "Enter the value for n: "
read n
echo "Enter the value for x: "
read x

(echo $n; echo $x) | ./c_src/problema2 > c_output.txt
(echo $n; echo $x) | (cd go_src && go run main.go) > go_output.txt

# # Clean up intermediate files
# rm c_output.txt go_output.txt

# Extract timing information and write to results file
echo "Writing timing results to timing_results.txt"
echo "--- C Timing ---" > timing_results.txt
grep "Execution time" c_output.txt >> timing_results.txt
echo "" >> timing_results.txt
echo "--- Go Timing ---" >> timing_results.txt
grep "Execution time" go_output.txt >> timing_results.txt

echo "Done. Results are in timing_results.txt"
