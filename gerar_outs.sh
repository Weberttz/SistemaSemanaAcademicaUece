#!usr/bin/env bash

for entrada in tests/*.in; do
    esperado="${entrada%.in}.out"
    ./bin/eventos < "$entrada" > $esperado 
done