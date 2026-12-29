#!/bin/bash
# szship.sh KIT : README, scratch paths, census, queue
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad PYTHONDONTWRITEBYTECODE=1; k=$1; K=$S/codex_review/kits/$k; n=$(grep -c . $K/rows.txt); r=$(head -1 $K/rows.txt); z=$(tail -1 $K/rows.txt)
grep -q PRECHECK_PASS $K/logs/precheck.log || { echo "NO PRECHECK $k"; exit 1; }
cat > $K/README.md <<R
# $k: $n rows are compiled for size, as their addresses in Fable.exe show

Account A link-first kit, part of the clean-up before the next test build. Queue subject: $n rows are compiled for size, as their addresses in Fable.exe show.

- **What was wrong.** VC7.1 gives a function that it compiles for speed the section alignment 16, and one compiled for size the alignment 1. The linker then puts the first kind on a multiple of 16. Each of the $n rows (0x${r^^} to 0x${z^^}) stands on another address in Fable.exe, so its file was compiled for size. The row was compiled for speed, and a link of the source would move it and everything behind it.
- **The change is one line in each row:** \`#pragma optimize("s", on)\` before the first line of the code, as more than 5,000 landed rows have it, and a comment line with the reason.
- **Nothing else changes.** Each row was compiled with and without the line: its own function and every other function of the object keep their bytes, calls and names. Only the alignment goes from 16 to 1 (gate rule R1c).
- No name, table, header or test changes. No home change. No device.
$(cat $S/lanes/ED2/kit_$k/EXTRA.md 2>/dev/null)

Source of the list: agents/A/for_c/CLEANUP_2026-12-29/SIZE_MODE.tsv (1,323 rows measured on the objects of 4390cc42b0).
R
[ -d $K/_work ] && { mkdir -p $S/oc/szwork; rm -rf "$S/oc/szwork/${k:?}"; mv $K/_work $S/oc/szwork/$k; }
grep -rl "$S" $K | xargs -r sed -i "s#$S#\$S#g"
cd $S/wt_coord; bash $S/lfc/sync.sh 2>&1 | tail -1; LIM=900 bash $S/lfc/census_rows.sh $K 2>&1 | tail -1 | cut -c1-160
bash $S/lfc/ship.sh $k rebuild/candidates/manual/pending/2026-12-29_a a "land: queue $k, $n rows are compiled for size, as their addresses in Fable.exe show" </dev/null 2>&1 | grep -E "STOP|land:|body|STALE|BAD|SCRATCH|ASM|fresh|LOCAL" | cut -c1-200; bash $S/lfc/sync.sh 2>&1 | tail -1; grep -c "^$k" $S/landq.txt
