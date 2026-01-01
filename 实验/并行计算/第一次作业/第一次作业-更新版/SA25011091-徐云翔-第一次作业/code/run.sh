#!/usr/bin/bash
echo "-----------------编译-------------------------"
g++ conv/conv.cpp -fopenmp -Iconv -lm -lpthread -obuild/conv
g++ prefix_sum/prefix_sum.cpp -fopenmp -lpthread -Iprefix_sum -obuild/prefix_sum
echo "-----------prefix_sum 运行示例----------------"
./build/prefix_sum 1000000 4 123
echo "---------------conv 运行示例------------------"
./build/conv data/input.png data/output.png 5 4
