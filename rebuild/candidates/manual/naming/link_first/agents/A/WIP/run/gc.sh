#!/bin/bash
# gc.sh X Y : click at a place of the game's own screen: both pointers to the corner, then small steps
python3 $S/run_retail/x.py rel -1400 -1000; sleep .5; python3 $S/run_retail/x.py rel $1 $2 press
