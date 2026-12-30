# fin1.sh: refresh of C_NCURE_6 on the lane's head after HEAD MOVED (written 29 December 19:55, NOT run yet); needs the ticket or a free lane
S=SCRATCH; L=$S/lanes/CB3; N=$L/nc6; K=C_NCURE_6; I=$L/in/$K; H=$S/wt_cb3_t; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; st(){ echo "STOP $*"; exit 1; }
P=$(cat $L/sh2/PIN); [ "$(git -C $H rev-parse HEAD)" = $P ] || st tree not at PIN
[ -z "$(git -C $H status --porcelain -- rebuild tools ghidra_out | head -1)" ] || st not clean
grep -q CABILITYDEF_STATGETTYPENAME $H/rebuild/include/engine/CAbilityDef.h || st "C_WSCRIPT_1 has not landed on this head"
if grep -q CTCTAVERNGAME_VECTORS $H/rebuild/include/engine/CTCTavernGame.h; then echo "CTCTavernGame.h: switch landed with C_NTEXT_8, header leaves the kit"; mkdir -p $S/swarm/hdr/$K/out; mv $S/swarm/hdr/$K/CTCTavernGame.h.diff $S/swarm/hdr/$K/out/ 2>/dev/null; rm -f $L/sh2/nc6/CTCTavernGame.h.diff; fi
python3 $N/hdr.py || st hdr
rm -rf $N/pin/new; mkdir -p $N/pin/new; cp -r $I/hdr $N/pin/new/engine; python3 $H/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py $H/rebuild/include $N/pin/new $(ls $I/hdr | sed 's|^|engine/|') || st pin
for h in $(ls $I/hdr); do cp $N/pin/new/engine/$h $I/hdr/$h; cp $N/pin/new/engine/$h $N/inc/engine/$h; D=$S/swarm/hdr/$K/$h.diff; diff -u --label a/rebuild/include/engine/$h --label b/rebuild/include/engine/$h $H/rebuild/include/engine/$h $I/hdr/$h > $N/d.tmp; diff <(grep '^[+-]' $N/d.tmp) <(grep '^[+-]' $D) > /dev/null || echo "HUNK changed $h"; cp $N/d.tmp $D; cp $D $L/sh2/nc6/; done
python3 - $I $H <<'P'
import sys,glob,hashlib,os
I,H=sys.argv[1:];h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest();B=dict(l.rstrip('\n').split('\t') for l in open(I+'/BASE.tsv'));o=[]
for b in sorted(os.listdir(I+'/hdr')):o.append(('/rebuild/include/engine/'+b,h(H+'/rebuild/include/engine/'+b)))
for r in open(I+'/rows.txt').read().split():
    v=h(glob.glob(H+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0]);o.append((r,v))
    if B.get(r)!=v:print('STOP SOURCE changed at the head:',r)
open(I+'/BASE.tsv','w').write(''.join('%s\t%s\n'%x for x in o))
P
rm -rf $L/nv/vtp/$K; bash $N/vt.sh; cat $L/nv/vtp/$K.txt | grep -v ' OK$'
bash $N/co.sh; cut -f2 $N/retail.tsv | sort | uniq -c; bash $N/uc.sh; bash $N/vtg.sh | tail -2; python3 $N/al.py | tail -1
bash $N/chk.sh $K nc6/ck; for f in lm slots leaf slot0 census hdrpol sel calltgt clash_t callers uckpre; do echo "== $f"; tail -4 $N/ck/$f.out | cut -c1-300; done; grep "not PASS" $L/d1/pt_$K.log; grep '^==' $L/d1/chk_$K.out
python3 $N/six/run.py > $N/6b.out 2>&1; tail -9 $N/6b.out | cut -c1-300
python3 $N/logs6b.py $N/six/6b.log $N/six/out/STRONGDEF.txt "trial objects" | head -2 | cut -c1-200
bash $N/off.sh; grep -E '^==|differ:|rows checked' $N/off.out
python3 $N/logs.py; python3 $N/readme.py > /dev/null || echo "STOP readme"
echo FIN1DONE
