# fin.sh KIT : everything between PRE6 OK and the sha to main (after.sh, lcl, mkchecks, mktabs, mkreadme, rkreadme, fillchk, edits.patch out, hashes) -> r/KIT/fin.out
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; X=$S/codex_review/kits/$K
tail -3 $L/bk_$K.out | grep -q "PRE6 OK" || grep -q "PRE6 OK $K" $L/bk_$K.out || { tail -1 $L/bk_$K.out | grep -q "^PRE6 STOP $K" && grep -q "^REFOK $K: " $S/codex_review/kits/$K/logs/refok.txt 2>/dev/null; } || { echo "FIN STOP no PRE6 OK"; exit 1; }
for i in $(seq 1 40); do { grep -q "GO done $K" $L/r/$K/go.out || { [ "$(tail -1 $L/r/$K/rk3.txt 2>/dev/null)" = "RK3 done" ] && [ $L/r/$K/rk3.txt -nt $L/bk_$K.out ]; }; } && break; sleep 5; done; { grep -q "GO done $K" $L/r/$K/go.out || { [ "$(tail -1 $L/r/$K/rk3.txt 2>/dev/null)" = "RK3 done" ] && [ $L/r/$K/rk3.txt -nt $L/bk_$K.out ]; }; } || { echo "FIN STOP: go.sh has not written rk3 yet"; exit 1; }   # rk3 (used copies, tables) runs behind PRE6; 2026-12-27: or rk3.sh run by hand after the restart, its result newer than the build
bash $L/tools/after.sh $K
. $L/e_g.sh; export L FABLE_EXE
python3 $L/tools/lcl.py $K > $L/r/$K/lcl.tsv; python3 $L/tools/mkchecks.py $K || echo "FIN: mkchecks MISSING"
python3 $L/r/mktabs.py $K 2>&1 | tail -3 | cut -c1-300; cd $L/r/$K; python3 $L/r/$K/mkreadme.py 2>&1 | tail -4 | cut -c1-400
(bash $L/tools/rk2.sh $K)   # again: the census of landed rows is filled after go.sh ran it (C_JACKRUSH_1, 2026-12-25 20:16: an old text was named as an open caller)
python3 $L/tools/rkreadme.py $K | tail -3 | cut -c1-300; python3 $L/tools/selchange.py $K | tail -2 | cut -c1-300; python3 $L/tools/fillchk.py $K; python3 $L/tools/selins.py $K; python3 $L/tools/after_note.py $K; python3 $L/tools/extrarows.py $K
if [ -f $X/logs/edits.patch ]; then mkdir -p $L/keep/$K; cp $X/logs/edits.patch $L/keep/$K/edits.patch && cmp $X/logs/edits.patch $L/keep/$K/edits.patch && rm "$X/logs/edits.patch"; fi
(cd $S/wt_cb2_g; python3 $S/research/viewcheck.py $X | grep -v '^old' | tail -5 | cut -c1-250)   # main, 2026-12-25 18:52: REVIEW must be 0 or explained
python3 $L/tools/slotcnt.py $(find $X/stage -name "*.h" -o -name "*.cpp") $X/README.md | cut -c1-250   # slot numbers against Fable.exe (main, 2026-12-25 19:0x)
python3 $L/tools/cmtstale.py $(find $X/stage -name "*.h" -o -name "*.cpp" | grep -v /tests/)   # comments the kit makes wrong (main, 2026-12-25 19:4x)
python3 $L/tools/ptrcmt.py $(find $X/stage/rebuild/src -type f); NEW="$L/r/$K/new_names.tsv" python3 $L/tools/sigcmt.py $S/wt_cb2_g - $(find $X/stage/rebuild/src -type f -name "*_[0-9a-f]*.cpp")   # pointer class beside a table address; parameter lists in title and Callees lines against the PDB names
python3 $L/tools/retbytes.py $(find $X/stage -name "*.cpp" | grep -v /tests/) | cut -c1-300   # comments against the bytes (main, 2026-12-25 19:4x): BAD must be 0
python3 $L/tools/slotline.py $K | cut -c1-300   # slot names against the names of the homes (main, 2026-12-26)
find $X -type f -size +390k | sed 's/^/FIN BIG /'; bash $L/tools/hashes.sh $K | tail -2; echo "FIN DONE $K $(date +%T)"
