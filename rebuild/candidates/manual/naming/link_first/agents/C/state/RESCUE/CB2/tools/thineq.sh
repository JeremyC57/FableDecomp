# thineq.sh KIT : the rows that the trial (r/KIT/tall) calls DIFF, each compared with Fable.exe in the object of its parent (thin rows); the function name comes from new_names.tsv, else self_symbols.tsv
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; cd $S/wt_cb2_h
export FABLE_EXE="/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe"; grep -E '^[0-9a-f]{8} DIFF' $R/tall | cut -c1-8 | while read a; do p=$(python3 $L/r/thinp.py $K $a); n=$(awk -F'\t' -v a=$a '$1==a{print $2}' $R/new_names.tsv | head -1); [ -n "$n" ] || n=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | head -1)
 [ -n "$p" ] || { echo "$a NOT THIN: DIFF counts"; continue; }
 echo "$a in $p: $(python3 $L/tools/eqretail.py $R/e/$p.obj $a "^$(printf '%s' "$n" | sed 's/[][?$^.*+(){}|\\]/\\&/g')\$" | sed -n 1p)"; done
