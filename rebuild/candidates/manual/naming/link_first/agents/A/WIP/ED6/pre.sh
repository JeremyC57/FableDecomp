#!/bin/bash
# pre.sh PART : objects of HEAD's and of the stage's texts (w/PART/oh, w/PART/on), leaf lines, tables, usable for may/copies/tests
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; P=$1; D=$N/w/$P
python3 -B - $P <<'P'
import os,sys,re,glob,shutil
sys.path.insert(0,os.getcwd()); from base import *
d='w/'+sys.argv[1]
for a in open(d+'/rows').read().split():
    r='rebuild/src/compiled/'+ent[a]['Source']; q=d+'/'+r
    if not os.path.exists(q): os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(W+r,q); print('HEAD text kept',a)
    h=d+'/head/'+r; os.makedirs(os.path.dirname(h),exist_ok=True); shutil.copyfile(W+r,h)
P
python3 -B leaf.py w/$P @w/$P/rows; python3 -B tables.py C_ONE_$P w/$P/rows w/$P w/$P/tab 2>&1 | cut -c1-250
split -n l/2 -d w/$P/rows w/$P/rows.; rm -rf $D/on $D/oh
for i in 0 1; do ( python3 -B sample.py w/$P/rows.0$i w/$P w/$P/on; python3 -B sample.py w/$P/rows.0$i w/$P/head w/$P/oh ) & done; wait; ls $D/on/obj | wc -l; ls $D/oh/obj | wc -l
