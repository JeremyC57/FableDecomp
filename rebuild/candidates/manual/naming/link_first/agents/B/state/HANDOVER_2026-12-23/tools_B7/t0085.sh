B=LANEROOT/p9_b7; cd $B; source env2; X=SCRATCH
t2(){ python3 $X/m.py $*; bash tools2/try_hw.sh $B/kfl 0085d180 $B/kfl/p/0085d180.cpp > $X/t.out; r=$(head -1 $X/t.out | grep -o "grade [^ ]*"); n=$(grep NEQ $X/t.out | awk '{print $3}' | tr '\n' ' '); o=""; for x in 0085e470 0085ebb0; do sy=$(awk -F'\t' -v x=$x '$1==x&&$4==x{print $3}' kfl/HAND.tsv); o="$o $(python3 tools2/homecmp.py kfl/no/$x.obj "$sy" kfl/g/0085d180/0085d180.obj "$sy" 2>&1| head -1 | cut -c1-26)"; done; echo "$r | NEQ $n |$o"; }
A="FABLE_RETAIL_STLP_VECTOR_ASSIGN FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE FABLE_STLP_OUTOFLINE_UNINIT_COPY FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE FABLE_RETAIL_STLP_FILL_NOINLINE FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY FABLE_RETAIL_STLP_COPY_NOINLINE"
for m in $A; do echo "+$m: $(t2 $m)"; done; for m in $A; do echo "all but $m: $(t2 $(echo $A | sed "s/$m\b//"))"; done
rm -f kfl/p/0085d180.cpp; echo DONE
