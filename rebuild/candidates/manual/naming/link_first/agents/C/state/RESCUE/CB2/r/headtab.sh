# headtab.sh OUT ROW.. : class tables of rows at HEAD (tree wt_cb2_g) against Fable.exe (vtgate2 of the gate, step 6)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; O=$1; shift; W=$S/wt_cb2_g; cd $W; export FABLE_ROOT=$W W HT=$W; LC=$LT/coordinator; [ -f $LC/vtgate2.py ] || LC=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator
export VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv; D=$L/r/headtab; mkdir -p $D; : > $O
for a in "$@"; do python3 - $a $D <<'Q'
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad'; a,D=sys.argv[1:3]; sys.argv=[sys.argv[0],D]; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
h=C.cc(a,'head'); print(h)
Q
o=$D/$a.head.obj; [ -f $o ] || { echo "$a NO OBJ" >> $O; continue; }; timeout 300 python3 -B $LC/vtgate2.py $o > $D/$a.txt 2>&1; echo "$a $(tail -1 $D/$a.txt) | $(grep '??_7' $D/$a.txt | grep -v ' OK' | cut -c1-140 | tr '\n' ';')" >> $O; done; echo HT_DONE >> $O
