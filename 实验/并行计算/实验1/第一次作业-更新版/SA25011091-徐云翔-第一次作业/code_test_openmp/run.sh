#!/usr/bin/bash
echo "-----------------编译-------------------------"
g++ -std=c++11 -O2 conv/conv.cpp -Xpreprocessor -fopenmp -lomp -Iconv -lm -obuild/conv
g++ -std=c++11 -O2 prefix_sum/prefix_sum.cpp -Xpreprocessor -fopenmp -lomp -Iprefix_sum -obuild/prefix_sum
echo "-----------prefix_sum 运行示例----------------"
./build/prefix_sum 1000000 4 123
echo "---------------conv 运行示例------------------"
./build/conv data/input.png data/output.png 5 4
