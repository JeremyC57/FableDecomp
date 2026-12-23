#!/bin/bash
# inc2.sh KIT : inc.sh in the own clone w2 (free while the shared worktree holds a gate)
exec 8>/opt/fable_lane/p9_b4/w2.lock; flock 8; source /opt/fable_lane/p9_b4.env; B=$S/p9_b4; bash $B/tools/throw.sh; export S W=$B/w2 FABLE_ROOT=$B/w2; cd $W
nice -n 10 python3 /opt/fable_lane/p9_b6/tools/inctests.py $1 > $S/codex_review/kits/$1/logs/inc_tests.log 2>&1; cat $S/codex_review/kits/$1/logs/inc_tests.log | cut -c1-200; git reset -q --hard; git clean -fdq -- rebuild
