# st6fix.sh KIT: RS1's step6.sh compiles the emitter rows of VT_GONE.tsv from the worktree (HEAD's text), does not hand HEAD's object to vtbetter.py and reads the bindings of HEAD. The gate (land_check.sh) takes the kit's own object
# when the emitter is a row of the kit, sets VTB_HEAD_OBJ, and has applied TABLE_CHANGES.tsv to the bindings (step 3) before it reads the tables (step 6). This does the same for the rows that stopped, with the gate's vtgate2.py and
# vtbetter.py, and writes the new verdict into KIT.step6.txt (D1, 2026-12-27: HEAD's object and the bindings added)
source SCRATCH/lanes/CB3/cb.sh; cd $W; K=$1; D=$L/b/$K; V=$D/_work/vt; C=$PWD/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; F=$L/$K.step6.txt
export VTG_HEAD_BINDINGS=$PWD/rebuild/oracles/reloc_bindings.tsv; [ -s $D/SELF_SYMBOLS.tsv ] && export VTG_EXTRA=$D/SELF_SYMBOLS.tsv
grep -q " STOP" $F || exit 0; mkdir -p $D/_work/vtk; X=$D/_work/vtk/tree; rm -rf $X; mkdir -p $X/rebuild/oracles
for f in $W/* $W/.git; do [ $(basename $f) = rebuild ] || ln -s $f $X/; done; for f in $W/rebuild/*; do [ $(basename $f) = oracles ] || ln -s $f $X/rebuild/; done; for f in $W/rebuild/oracles/*; do [ $(basename $f) = reloc_bindings.tsv ] || ln -s $f $X/rebuild/oracles/; done
python3 - $D/TABLE_CHANGES.tsv $VTG_HEAD_BINDINGS $X/rebuild/oracles/reloc_bindings.tsv <<'P' || exit 1
import sys,csv
ch=[r for r in csv.DictReader(open(sys.argv[1]),delimiter='\t',quoting=csv.QUOTE_NONE)]; off={(r['symbol'].split(' -> ')[0],r['target'].lower()) for r in ch if r['action'] in('delete','replace')}
new=[((r['symbol'].split(' -> ')[-1]),r['target'].lower(),r['witness']) for r in ch if r['action'] in('add','replace')]
L=open(sys.argv[2],encoding='utf-8').read().split('\n'); keep=[l for l in L if l and (l.split('\t')[0],(l.split('\t')+[''])[1].lower()) not in off]; n=len(L[1].split('\t')); have={tuple(l.split('\t')[:2]) for l in keep}
keep+=['\t'.join(([s,a,w]+['']*n)[:n]) for s,a,w in new if (s,a) not in have]; open(sys.argv[3],'w',encoding='utf-8').write('\n'.join(keep)+'\n'); print('bindings: off',len(off),'on',len(new))
P
export W=$X FABLE_ROOT=$X; g() { python3 $C/vtgate2.py "$1"; }
[ -f $D/VT_GONE.tsv ] && for e in $(awk -F'\t' 'NR>1{print $3}' $D/VT_GONE.tsv | sort -u); do o=$D/_work/obj/$e.new.obj; if [ -f $o ]; then g $o > $D/_work/vtk/vt_$e.txt 2>&1; else cp $V/vt_$e.txt $D/_work/vtk/; fi; done
for a in $(grep " STOP" $F | cut -c1-8); do
  g $D/_work/obj/$a.new.obj > $D/_work/vtk/n_$a.txt 2>&1; g $D/_work/obj/$a.head.obj > $D/_work/vtk/h_$a.txt 2>&1
  if VTB_HEAD_OBJ=$D/_work/obj/$a.head.obj python3 $C/vtbetter.py $a $D/_work/vtk/h_$a.txt $D/_work/vtk/n_$a.txt $D/VT_GONE.tsv $D/_work/vtk > $D/_work/vtk/b_$a.txt 2>&1; then sed -i "s/^$a STOP.*/$a BETTER/" $F; echo "$a BETTER (read as the gate does: kit's emitter objects, HEAD's object, bindings after step 3)"; else echo "$a still stops"; cat $D/_work/vtk/b_$a.txt; fi; done; rm -rf $X
