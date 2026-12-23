# quick.sh DIR : compiles HEAD's and the new text of the rows in DIR/plan.txt (address, source) at the row's path and runs leafeq --number-symbol
D=$1; T=tools/decomp_pipeline/linux_lane/lane_tools
while IFS=$'\t' read -r a src; do p=rebuild/src/compiled/$src; cp $p $D/$a.new.cpp; q=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv)
  git show HEAD:$p > $p; timeout 200 nice -n 10 python3 -I $T/c32x/fx/cc.py $p $D/$a.h.obj > $D/$a.log 2>&1 </dev/null; cp $D/$a.new.cpp $p
  timeout 200 nice -n 10 python3 -I $T/c32x/fx/cc.py $p $D/$a.n.obj >> $D/$a.log 2>&1 </dev/null || { echo "$a DOES NOT COMPILE"; tail -3 $D/$a.log; continue; }
  echo "$a $(python3 $T/coordinator/kit/leafeq.py --retail-addr $a --number-symbol $D $a "$FABLE_EXE" rebuild/oracles/reloc_bindings.tsv $D/$a.h.obj $D/$a.n.obj "$q" "$q" | tail -4 | tr '\n' '|' | cut -c1-330)"; done < $D/plan.txt
