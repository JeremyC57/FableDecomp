# chain_tch.sh: C_TCHOMES_1 in wt_cb4 (chain_nm.sh's way for new headers: one LOCAL throwaway commit, never pushed, dropped after the build)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh; cd $W; K=C_TCHOMES_1; I=$L/in/$K; NEW="rebuild/include/engine/CTCObstacle.h rebuild/include/engine/CTCOverheadDisplay.h"
git checkout -q -- .; git checkout -q --detach origin/FullDecomp; B=$(git rev-parse HEAD); echo "$K base ${B:0:10}"
for f in $NEW; do cp $I/hdr/$(basename $f) $f; done; git add -- $NEW; git -c user.name=cb3 -c user.email=cb3@localhost commit -q -m "THROWAWAY (never pushed): new headers for $K" -- $NEW || exit 1
ENVF=$L/cb.sh bash $L/tools/mk.sh $K $I/KIT.tsv $I/MODEL.tsv "python3 $L/tools/aptch.py" --hand $I/HAND.tsv --headers > $L/$K.build.log 2>&1; tail -4 $L/$K.build.log
grep -q "^BUILT" $L/$K.build.log || { git checkout -q -- .; git checkout -q --detach $B; echo "BUILD STOP $K"; exit 1; }
bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1; tail -12 $L/$K.step6.txt; [ -s $L/b/$K/VT_ACCEPT.tsv ] && python3 $L/tools/vtsay.py $K
python3 - $NEW <<'P'
import sys,os,hashlib
for f in sys.argv[1:]:
  for d in (os.environ['L']+'/b/C_TCHOMES_1',os.environ['KITS']+'/C_TCHOMES_1'):
    b=open(f,'rb').read(); q=d+'/stage/'+f; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(b)
    p=d+'/FILES.tsv'; t=open(p).read()
    if f not in t: open(p,'a').write(('' if t.endswith('\n') else '\n')+'\t'.join([f,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+f,'add',''])+'\n')
P
git checkout -q -- .; git checkout -q --detach $B; for f in $NEW; do [ -e $f ] && echo "header still there"; done
bash $L/tools/post_cb.sh $K ${B:0:10} "seven homes of class table functions" $L/notes_tch.txt > $L/$K.post.log 2>&1; tail -4 $L/$K.post.log; tail -2 $L/$K.pk5.txt; echo "CHAINDONE $K $B"
