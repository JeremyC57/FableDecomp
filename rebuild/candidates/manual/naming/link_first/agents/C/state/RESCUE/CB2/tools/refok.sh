# refok.sh KIT : for a kit with accepted copies (DIFFCOPY_REF.tsv + VT_ACCEPT.tsv) that stopped in the pre-check. Writes logs/refok.txt with a line REFOK (never a PRE6 line, never into
# bk_KIT.out; main, 2026-12-27) only when steps 5 and 6 are the only stops, refchk.sh answered yes for every row that step 5 stops at, and every step 6 result is the recorded one (the comparison of land_check.sh line 529).
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; X=$S/codex_review/kits/$K; O=$L/bk_$K.out; V=$L/w_$K/$K/_work/vt; R=$L/r/$K
f() { grep -vE '^\s*[0-9]+ OK |^VTG_EXTRA' "$1" | sed -E 's/^[0-9a-f]*(\.new)?\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }; no() { echo "REFOK STOP $K: $1"; exit 1; }
tail -1 $O | grep -q "^PRE6 STOP $K" || no "the last line is not PRE6 STOP"
grep -q "steps 1 to 4: KIT_${K}_PRECHECK_PASS" $O || no "steps 1 to 4"; grep -q "^4c: .* 0 BAD, 0 BAD VALUE" $O || no 4c; grep -q "^4d: .* 0 rows differ, 0 not read, 0 without an object" $O || no 4d
grep -q "^strong-definition pre-check:.*, 0 clashes," $O || no 6b; grep -q "^new-self check.*, 0 pre-existing outside copies" $O || no "6b outside copies"; grep -q "definers gained 0" $O && grep -q "^7b:  OK" $O || no 7b
grep "^NEQ gained" $O | awk '{print $3}' | sort -u > $R/refok.5; awk '$2=="yes"{print $1}' $R/refchk.out | sort -u > $R/refok.y; [ -s $R/refok.5 ] && [ -z "$(comm -23 $R/refok.5 $R/refok.y)" ] || no "step 5: a row without a yes"
[ "$(grep -c '^NEQ gained' $O)" = "$(sed -n 's/^step 5 ahead: rows [0-9]*, stops \([0-9]*\)$/\1/p' $O)" ] || no "step 5: another stop"
n=0; for a in $(grep ' STOP ' $O | awk '$1 ~ /^[0-9a-f]{8}$/{print $1}' | sort -u) $(tail -n +2 $X/VT_ACCEPT.tsv | cut -f1); do diff <(f $V/n_$a.txt) <(f $X/logs/vt_$a.expected) > /dev/null || no "step 6: $a is not as recorded"; n=$((n+1)); done
mkdir -p $L/extra/$K/logs; echo "REFOK $K: the stops of steps 5 and 6 are the $(grep -c . $R/refok.5) recorded copies ($(date +%T); harmless_copy.py allows each, $(tail -n +2 $X/VT_ACCEPT.tsv | wc -l) table results are as recorded); every other step of the pre-check is clean" | tee $L/extra/$K/logs/refok.txt > $X/logs/refok.txt; cat $X/logs/refok.txt
