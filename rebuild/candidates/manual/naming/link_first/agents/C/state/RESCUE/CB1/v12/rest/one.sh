#!/bin/bash
# one.sh ROW...: compile and compare
for a in "$@"; do ERR=${ERR:-4} timeout 60 bash $L/v12/rest/comp.sh $a; (cd $W; PYTHONPATH=$L/t python3 $L/v12/rest/own.py $a | cut -c1-260); done
