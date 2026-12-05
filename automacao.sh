#!usr/bin/env bash

for i in {1..6}; do 
    ./bin/eventos < tests/t0$i.in > tests/t0$i.out 
done