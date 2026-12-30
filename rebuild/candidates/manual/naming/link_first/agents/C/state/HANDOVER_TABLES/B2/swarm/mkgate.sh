#!/bin/bash
# mkgate.sh: the gate tree new (plain copies) at the branch head, then the landed batches compared with the index
S=SCRATCH; cd /home/user/FableDecomp; [ -e $S/wt_gate ] && { echo exists; exit 1; }
until [ ! -e $S/wt_gen/rebuild/candidates/manual/pending ] && [ ! -e $S/wt_cd2_t/rebuild/candidates/manual/pending ]; do sleep 5; done
nice -n 10 git worktree add --detach $S/wt_gate HEAD > $S/tmpw/wtg.log 2>&1 || { tail -3 $S/tmpw/wtg.log; exit 1; }
cd $S/wt_gate || exit 1; git ls-files -s rebuild/candidates/manual/batches | awk '{print $2}' > $S/tmpw/idx.sha; git ls-files rebuild/candidates/manual/batches | nice -n 10 git hash-object --stdin-paths > $S/tmpw/wt.sha
wc -l < $S/tmpw/idx.sha; cmp $S/tmpw/idx.sha $S/tmpw/wt.sha && echo SAME; find rebuild tools ghidra_out -type f -links +1 | wc -l; git rev-parse --short HEAD; df -m / | tail -1
