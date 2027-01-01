#!/bin/bash
# gwrun.sh : one compile at a time: every script row of the wave against HEAD (gs_all.txt), the rows that only include a local GetPItem at HEAD (L/w/gwinc)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; export J7=1
rm -rf $L/w/GWH/on; python3 $KEEP/chk7.py $L/w/GWH $(cat $L/w/gwh_rows) > $L/w/gs_all.txt 2>&1
python3 -c "
import sys,os; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
comp(None,open(L7+'w/gw_inc_rows').read().split(),L7+'w/gwinc')"; echo GWRUN END >> $L/w/gs_all.txt
