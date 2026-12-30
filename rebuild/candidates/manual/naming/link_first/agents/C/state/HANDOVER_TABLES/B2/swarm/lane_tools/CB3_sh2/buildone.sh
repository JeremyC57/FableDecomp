# buildone.sh KIT NAMESDIR "TITLE": lays NAMESDIR/in/KIT into lane 3, build line (the lane's own pre-check left out), then builderrun.sh. Log sh2/build_KIT.out; end word BUILDONEEND
S=SCRATCH; L=$S/lanes/CB3; K=$1; N=$S/swarm/$2; I=$N/in/$K; D=$L/in/$K; F=$L/sh2/build_$K.out
[ "$(cat $S/swarm/tickets/lane3/KIT 2>/dev/null)" = $K ] || { echo "STOP no ticket"; exit 1; }; [ -s $N/ahead/log/6b.txt ] && grep -q ', 0 clashes,' $N/ahead/log/6b.txt || { echo "STOP no clean 6b"; exit 1; }
[ -e $D ] && { echo "STOP $D is there"; exit 1; }; mkdir -p $D; cp -r $I/src $I/tests $I/hdr $I/logs $D/; cp $I/*.tsv $I/*.txt $D/; cp $I/NEW $D/ 2>/dev/null; cp $I/NOHOME.add $D/ 2>/dev/null; cp $I/README.md $L/sh2/README_$K.md; cp $I/model.tsv $D/MODEL.tsv; rm -f $D/model.tsv $D/STATE.txt; cp $N/ahead/log/6b.txt $D/logs/6b.txt; touch $D/logs/6b.txt; printf 'row\tedit\tfile\n' > $D/EDITS.tsv
sed 's,rebuild/include/,,' $I/HDRPATH.tsv > $D/HDRPATH; [ -f $D/VT_GONE.tsv ] || printf 'address\thead_table\temitter\temitter_table\n' > $D/VT_GONE.tsv
K=$K python3 - <<'P'
import hashlib,glob,os
S='SCRATCH'; W=S+'/wt_cb3_t'; D=S+'/lanes/CB3/in/'+os.environ['K']; h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); o=[]
HP=dict(l.split('\t') for l in open(D+'/HDRPATH').read().splitlines())
for p in sorted(glob.glob(D+'/hdr/*')):
    q='/rebuild/include/'+HP[os.path.basename(p)]
    if os.path.exists(W+q): o.append(q+'\t'+h(W+q))
for r in open(D+'/rows.txt').read().split(): o.append(r+'\t'+h(glob.glob('%s/rebuild/src/compiled/%s/%s/*_%s.cpp'%(W,r[:2],r[2:4],r))[0]))
open(D+'/BASE.tsv','w').write('\n'.join(o)+'\n')
P
mkdir -p $L/nopreb; touch $L/nopreb/$K
while :; do nice -n 5 bash $L/sh2/build6.sh $K "$3" > $F 2>&1; grep -q 'STOP census\|STOP disk' $F || break; tail -2 $F; sleep 60; done; tail -8 $F | cut -c1-300
[ -z "$(comm -23 <(sort $D/rows.txt) <(tr " " "\n" < $S/codex_review/kits/$K/rows.txt | grep . | sort))" ] || { echo "STOP rows left out"; cut -c1-250 $S/codex_review/kits/$K/LEFT.tsv; echo BUILDONEEND; exit 1; }
grep -q LINEDONE $F && bash $S/swarm/builderrun.sh $K CB3; echo BUILDONEEND
