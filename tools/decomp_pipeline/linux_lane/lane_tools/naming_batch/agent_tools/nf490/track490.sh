#!/usr/bin/env bash
# track490.sh: tracker dry run HEAD (no batch) v new ($BATCHES), sandbox482 each, then trackdiff482 -> work/TRACKER_EFFECT.tsv
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF490; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
timeout 2400 python3 tools/sandbox482.py $W/work/sb_head > work/sb_head.log 2>&1
timeout 2400 python3 tools/sandbox482.py $W/work/sb_new $BATCHES > work/sb_new.log 2>&1
python3 tools/trackdiff482.py work/sb_head/status/rec.json work/sb_new/status/rec.json work/TRACKER_EFFECT.tsv > work/trackdiff.log 2>&1
echo done > work/track490.done
