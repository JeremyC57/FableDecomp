# pre6.sh KIT WORKDIR : the whole pre-check: pre6_steps.sh (steps 1 to 4 by the kit's own land_check.sh with LAND_PRE=1, whose last line is PRECHECK_PASS; then 3d, 5, 4c, 4d, 6b, 6, 7b).
# (main, 2026-12-25) logs/precheck.log of the kit held only the first part, so its PRECHECK_PASS stood there although 5 and 6b had stopped. It now holds both parts and ends with
# one line for the whole: PRE6 OK or PRE6 STOP; the PASS line of the first part is marked as a part.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; X=$S/codex_review/kits/$K; T=$L/$K.pre6.txt
bash $L/tools/pre6_steps.sh "$@" 2>&1 | tee $T
{ sed 's/^\(\S*PRECHECK_PASS\)$/\1 (steps 1 to 4 only; the result of the whole pre-check is the last line)/' $L/$K.precheck.log; echo "== steps 3d, 5, 4c, 4d, 6b, 6 and 7b"; cat $T; } | sed "s#$S#\$S#g" > $X/logs/precheck.log
