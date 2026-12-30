#!/bin/bash
# eq7.sh KIT HEADOBJ NEWOBJ LEAFS_TREE : gate steps 7c / 7d (land_check.sh) on a BUILT kit with objects at hand; reports only. Last line EQ7 KIT pass N stop M
S=SCRATCH; K=$1; H=$2; N=$3; NR=$S/codex_review/kits/$K; T=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; L=$S/swarm/eq7/$K; mkdir -p $L; p=0; m=0
for a in $(tail -n +2 $NR/OWNERS.tsv | cut -f1); do [ -f $H/$a.obj ] && [ -f $N/$a.obj ] || { echo "NOOBJ $a"; m=$((m+1)); continue; }
 if grep -qP "^$a\t" $NR/LEAFEQ.tsv; then
  awk -F'\t' -v a=$a 'BEGIN{print "old\tnew"} $1""==a"" && NF>4{print $4"\t"$5 (NF>5 && $6!="" ? "\t"$6 : "")}' $NR/LEAFEQ.tsv > $L/m
  hl=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/LEAFEQ.tsv | head -1); nl=$(awk -F'\t' -v a=$a '$1""==a""{print $3}' $NR/LEAFEQ.tsv | head -1); { cat $L/m; printf '%s\t%s\n' "$hl" "$nl"; } > $L/k
  python3 $T/kit/lmap.py $H/$a.obj $N/$a.obj $L/k >> $L/m 2>$L/e || echo "LMAP $a"; r=$(python3 $T/kit/leafeq.py --retail-addr $a $H/$a.obj $N/$a.obj "$hl" "$nl" $L/m 2>&1); rc=$?; w=7d
 else awk -F'\t' -v a=$a '(NR==1 || $3=="" || $3""==a"") && $1 !~ /^\$([LT]|[A-Za-z_][A-Za-z0-9_]*\$[0-9]+$)/' $NR/RENAME.tsv > $L/m; python3 $T/kit/lmap.py --tables $H/$a.obj $N/$a.obj $L/m > $L/x 2>$L/e || echo "LMAP $a"; cut -f1,2 $L/x >> $L/m
  r=$(python3 $T/objeq_rename.py $H/$a.obj $N/$a.obj $L/m 2>&1); rc=$?; w=7c; fi
 if [ $rc = 0 ]; then p=$((p+1)); else m=$((m+1)); echo "STOP $w $a $(echo "$r" | tail -2 | tr '\n' ' ' | cut -c1-300)"; fi; done
echo "EQ7 $K pass $p stop $m"
