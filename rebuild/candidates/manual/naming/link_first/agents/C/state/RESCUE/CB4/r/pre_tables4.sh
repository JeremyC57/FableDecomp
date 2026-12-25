# r/pre_tables4.sh: copy of research/pre_tables.sh that compares with my own tree wt_cb4_t (at the head I give it)
# pre_tables.sh INPUTFOLDER OUTPUTFOLDER  (CB3, 2026-12-24)
# Before a build: compiles every row of INPUTFOLDER/rows.txt at HEAD and with the kit's text, and compares both.
#  1. Class tables, as gate step 6 does (vtgate2 + vtbetter). "STOP" = the gate would stop there.
#  2. Copies that differ from their home, used or not: "NEWDIFF" = the kit's object has one that HEAD's object does not have; the build tool refuses such a row.
# INPUTFOLDER: rows.txt (all rows with changed text, constructor rows included); src/ADDR.cpp; hdr/ headers (flat or with their path); HAND.tsv (owner old new target; self lines have owner = target).
# HEAD = the tree lanes/CB3/ht (read only for others; lanes/CB3/tools/htup.sh renews it, ask CB3). Delete OUTPUTFOLDER/t afterwards.
IN=$(cd "$1" && pwd) && O=$2 && [ -n "$O" ] && [ -f $IN/rows.txt ] || { echo "pre_tables.sh INPUTFOLDER EMPTY_OUTPUTFOLDER"; exit 2; }
case $O in /*) ;; *) O=$PWD/$O;; esac; [ -e $O/t ] && { echo "$O/t exists: take an empty folder"; exit 2; }
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh; export HTT=$S/wt_cb4_t; export W=$HTT FABLE_ROOT=$HTT FABLE_REPO=$HTT GEN4_WT=$HTT LT=$HTT/tools/decomp_pipeline/linux_lane/lane_tools; export N=$LT/naming_batch LC=$LT/link_first/coordinator; cd $W; K=$(basename $IN); T=$O/t; mkdir -p $O/h $O/n $T/rebuild; export IN
W0=$W; for x in ghidra_out tools; do ln -sfn $HTT/$x $T/$x; done; cp -as $HTT/rebuild/include $HTT/rebuild/src $HTT/rebuild/oracles $HTT/rebuild/manifest $T/rebuild/ 2>/dev/null
[ -d $IN/hdr ] && (cd $IN/hdr; find . -name '*.h' | while read f; do d=$(find $T/rebuild/include -path "*/${f#./}" -not -path "*/_quarantine/*" | head -1); [ -z "$d" ] && d=$T/rebuild/include/${f#./}; rm -f "${d:?}"; cp $f $d; done)
W=$HTT python3 - $K $T $O <<'P'
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT']; os.chdir(os.environ['HTT']); sys.path[:0]=[LT+'/naming_batch']; import census_pairs as CP
K,T,O=sys.argv[1:4]; ent=CP.catalog('.'); I=os.environ['IN']+'/'
rows=[r.strip() for r in open(I+'rows.txt') if r.strip()]
for r in rows:
    d=T+'/rebuild/src/compiled/'+ent[r]['Source']; s=I+'src/'+r+'.cpp'
    if os.path.exists(s): os.path.lexists(d) and os.remove(d); open(d,'w').write(open(s).read())
def cc(tree,r,o):
    subprocess.run(['timeout','90','nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],o]+[f for f in (ent[r].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True,cwd=tree,env=dict(os.environ,FABLE_ROOT=tree,W=tree,C32X_CC_TIMEOUT='80'))
hs={}
for l in open(I+'HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: hs[q[0]]=q[2]
ex=O+'/extra.tsv'; open(ex,'w').write(''.join(f'{a}\t{s}\n' for a,s in hs.items()))
G=os.environ['HTT']
hb=O+'/hb.tsv'; open(hb,'w').write(open(os.environ['HTT']+'/rebuild/oracles/reloc_bindings.tsv').read()) if os.path.exists(os.environ['HTT']+'/rebuild/oracles/reloc_bindings.tsv') else None
for r in rows:
    h=f'{O}/h/{r}.obj'; n=f'{O}/n/{r}.obj'
    for t,o in ((os.environ['HTT'],h),(T,n)):
        if not os.path.exists(o) or o==n: cc(t,r,o)
    if not os.path.exists(n) or not os.path.exists(h): print(r,'NOOBJ',os.path.exists(h),os.path.exists(n),flush=True); continue
    out=[]
    for o,e in ((h,''),(n,ex)):
        p=subprocess.run(['python3','-B',LT+'/coordinator/vtgate2.py',o],capture_output=True,text=True,env=dict(os.environ,W=G,FABLE_ROOT=G,VTG_EXTRA=e)); open(o+'.vt','w').write(p.stdout); out.append(p.stdout)
    if out[1].rstrip().endswith('GATE2 OK'): print(r,'OK',flush=True); continue
    p=subprocess.run(['python3','-B',LT+'/coordinator/vtbetter.py',r,h+'.vt',n+'.vt'],capture_output=True,text=True,env=dict(os.environ,VTG_HEAD_BINDINGS=hb))
    print(r,'BETTER' if p.returncode==0 else 'STOP',p.stdout.strip().replace('\n',' || ')[:600],p.stderr[-200:],flush=True)
print('VTPREDONE',K)
P
cd $W; V=$O
for x in n h; do D=$V/uk_$x; mkdir -p $D; rm -f $D/*; ls $V/$x/*.obj | while read f; do cp $f $D/$(basename $f); done; ls $D | sed 's/\..*//' | sort -u > $V/uk.rows; W=$W PYTHONPATH=$S/lanes/CB1/t FABLE_EXE=$FABLE_EXE python3 $S/lanes/CB1/t/usedcopies.py --all $D $V/uk.rows > $V/uk_$x.txt 2>&1; done
grep DIFF $V/uk_n.txt | cut -f1,2,7 | sort > $V/a; grep DIFF $V/uk_h.txt | cut -f1,2,7 | sort > $V/b; comm -23 $V/a $V/b | sed 's/^/NEWDIFF /'; grep -c NONAME $V/uk_n.txt | sed 's/^/NONAME lines: /'; echo PRETABDONE $K
