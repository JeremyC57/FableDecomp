# quick.sh : the 13 rows, HEAD's source with HEAD's headers against mine with mine (leafeq)
for a in ${*:-00c25de0 00c25e00 00c25e80 00c26010 00c27540 00c11710 00c11780 00c117f0 00c12000 00c12040 00c12880 00c1c210 00c1c220}; do p=$(cd $W; find rebuild/src/compiled/00/c1 rebuild/src/compiled/00/c2 -name "*_$a.cpp"); O=$L/eu
 T=$W/tools/decomp_pipeline/linux_lane/lane_tools; hf=$(grep -m1 -oP '^// Flags: \K(?!none).*' $O/h/$p); nf=$(grep -m1 -oP '^// Flags: \K(?!none).*' $W/$p)
 (cd $O/h; FABLE_ROOT=$O/h FABLE_REPO=$O/h W=$O/h timeout 150 nice -n 10 python3 -I $T/c32x/fx/cc.py $p $O/$a.h.obj $hf) > $O/$a.log 2>&1 </dev/null || { echo "$a HEAD does not compile: $(tail -1 $O/$a.log)"; continue; }
 (cd $W; timeout 150 nice -n 10 python3 -I $T/c32x/fx/cc.py $p $O/$a.n.obj $nf) >> $O/$a.log 2>&1 </dev/null || { echo "$a does not compile: $(grep -m2 error $O/$a.log)"; continue; }
 q=$(grep -m1 -oP '^// Leaf: \K\S+' $W/$p); o=$(awk -F'\t' -v a=$a '$1==a{print $2}' $W/rebuild/oracles/self_symbols.tsv); [ -n "$o" ] || o=$(grep -m1 -oP '^// Leaf: \K\S+' $O/h/$p); [ -n "$o" ] || o=$(llvm-nm $O/$a.h.obj | awk '$2=="T"{print $3}' | head -1); case $o in \?*|_*) ;; *) o=$(llvm-nm $O/$a.h.obj | awk '$2=="T"{print $3}' | head -1);; esac
 ns=""; [ $a = 00c1c220 ] && { ln -sfn "$FABLE_EXE" $O/exe; ns="--number-symbol $O $a $O/exe $O/bind.tsv"; }
 echo "$a $o -> $q: $(python3 $T/coordinator/kit/leafeq.py --retail-addr $a $ns $O/$a.h.obj $O/$a.n.obj "$o" "$q" $O/map.tsv 2>&1 | tail -3 | tr '\n' '|' | cut -c1-300)"; done
