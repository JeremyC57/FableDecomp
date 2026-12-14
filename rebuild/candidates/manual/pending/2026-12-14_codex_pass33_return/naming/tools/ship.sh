#!/bin/bash
# ship.sh gNN : compact check, refresh NOT_APPLIED, commit the group's notes (waits for a clean shared tree), print the commit
g=$1; G=$S/naming/$g; T=$S/naming/tools
python3 $T/stale.py $g || { echo "NOT SHIPPED: rerun the group"; exit 1; }
$T/check.sh $g | cut -c1-200; tail -n +2 $G/notes/DROPPED.tsv | cut -f3 | cut -c1-110 | sort | uniq -c | sort -rn | head -6
echo "census: $(cut -c1-110 $G/census.log); noobj $(wc -l < $G/CENSUS_NOOBJ.txt 2>/dev/null)"; echo "descriptive: $(cut -f1 $G/notes/DESCRIPTIVE.tsv | tail -n +2 | sort | uniq -c | tr '\n' ' ')"
grep -n "old class" $G/notes/README.md | grep -v "Per line" | cut -c1-200
python3 $T/notapplied.py > /dev/null
n=$(($(wc -l < $G/notes/GATES.tsv)-1)); $T/commit.sh "docs: naming $g staged and gated ($n rows)" $g | tail -2
cd /home/user/FableDecomp; git log --oneline -3 | grep "naming $g staged" | cut -c1-60
