# st6fix.sh KIT: RS1's step6.sh compiles the emitter rows of VT_GONE.tsv from the worktree (HEAD's text). The gate takes the kit's own object when the emitter is a row of the kit
# (land_check.sh, vtemit). This does the same for the rows that stopped, with the gate's vtbetter.py, and writes the new verdict into KIT.step6.txt
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; cd $W; K=$1; D=$L/b/$K; V=$D/_work/vt; C=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; F=$L/$K.step6.txt
export VTG_HEAD_BINDINGS=$PWD/rebuild/oracles/reloc_bindings.tsv; [ -s $D/SELF_SYMBOLS.tsv ] && export VTG_EXTRA=$D/SELF_SYMBOLS.tsv
[ -f $D/VT_GONE.tsv ] || exit 0; mkdir -p $D/_work/vtk
for e in $(awk -F'\t' 'NR>1{print $3}' $D/VT_GONE.tsv | sort -u); do o=$D/_work/obj/$e.new.obj; if [ -f $o ]; then python3 $C/vtgate2.py $o > $D/_work/vtk/vt_$e.txt 2>&1; else cp $V/vt_$e.txt $D/_work/vtk/; fi; done
for a in $(grep " STOP" $F | grep "STOP GONE" | cut -c1-8); do
  for x in h:head n:new; do python3 $C/vtgate2.py $D/_work/obj/$a.${x#*:}.obj > $D/_work/vtk/${x%:*}_$a.txt 2>&1; done
  if VTB_HEAD_OBJ=$D/_work/obj/$a.head.obj FABLE_EXE=$FABLE_EXE python3 $C/vtbetter.py $a $D/_work/vtk/h_$a.txt $D/_work/vtk/n_$a.txt $D/VT_GONE.tsv $D/_work/vtk > $D/_work/vtk/b_$a.txt 2>&1; then sed -i "s/^$a STOP.*/$a BETTER/" $F; echo "$a BETTER (emitter read from the kit's object)"; else echo "$a still stops"; cat $D/_work/vtk/b_$a.txt; fi; done
