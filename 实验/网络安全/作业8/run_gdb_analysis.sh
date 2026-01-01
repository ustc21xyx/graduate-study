#!/bin/bash
# Install GDB quietly
apt-get update > /dev/null 2>&1
apt-get install -y gdb > /dev/null 2>&1

# Function to run analysis
analyze() {
    FUNC_NUM=$1
    FUNC_NAME=$2
    echo "========================================"
    echo "Running Dynamic Analysis for $FUNC_NAME (Arg: $FUNC_NUM)"
    echo "========================================"
    
    # Run GDB
    # - run $FUNC_NUM: runs the program with argument
    # - bt: backtrace to see where we crashed
    # - info registers: see register state (especially EIP)
    # - x/16wx $esp: examine stack at crash
    gdb -batch \
        -ex "run $FUNC_NUM" \
        -ex "echo \n[CRASH DETECTED] Analyzing State:\n" \
        -ex "info registers eip ebp esp" \
        -ex "echo \n[Stack Content at ESP]:\n" \
        -ex "x/4wx \$esp" \
        ./homework08
    echo ""
}

analyze 1 "f00"
analyze 2 "f01"
analyze 3 "f02"
