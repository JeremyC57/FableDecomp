# chain_hdr.sh KIT GROUPTEXT [NOTES]: a kit of whole sources (in/KIT/src, tests, hdr, NEW = paths of new headers) in wt_cb4; new headers stand in one LOCAL throwaway commit (never pushed, dropped after the build)
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh}; cd $W; K=$1; I=$L/in/$K; NEW=$(cat $I/NEW 2>/dev/null)
git checkout -q -- .; git checkout -q --detach origin/FullDecomp-C; B=$(git rev-parse HEAD); echo "$K base ${B:0:10}"
if [ -n "$NEW" ] || [ -e $I/NOHOME.add ]; then for f in $NEW; do cp $I/hdr/$(basename $f) $f; done; X=; [ -e $I/NOHOME.add ] && { X=rebuild/oracles/nohome_copies.tsv; cat $I/NOHOME.add >> $X; }; git add -- $NEW $X; git -c user.name=cb3 -c user.email=cb3@localhost commit -q -m "THROWAWAY (never pushed): new headers for $K" -- $NEW $X || exit 1; fi
ENVF=${ENVF:-$L/cb.sh} bash $L/tools/mk.sh $K $I/KIT.tsv $I/MODEL.tsv "python3 $L/tools/aphdr.py $K" --hand $I/HAND.tsv $([ -d $I/hdr ] && echo --headers) $([ -f $I/PKD.tsv ] && echo --pk-debt $I/PKD.tsv) > $L/$K.build.log 2>&1; tail -4 $L/$K.build.log
grep -q "^BUILT" $L/$K.build.log || { git checkout -q -- .; git checkout -q --detach $B; echo "BUILD STOP $K"; exit 1; }
[ -f $I/VT_GONE.tsv ] && cp $I/VT_GONE.tsv $L/b/$K/
bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1; tail -12 $L/$K.step6.txt; [ -s $L/b/$K/VT_ACCEPT.tsv ] && python3 $L/tools/vtsay.py $K
[ -n "$NEW" ] && K=$K BASE_=$B python3 - $NEW <<'P'
import sys,os,hashlib,subprocess
K=os.environ['K']
for f in sys.argv[1:]:
  for d in (os.environ['L']+'/b/'+K,os.environ['KITS']+'/'+K):
    b=open(f,'rb').read(); q=d+'/stage/'+f; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(b)
    p=d+'/FILES.tsv'; t=open(p).read()
    h=subprocess.run(['git','show',os.environ['BASE_']+':'+f],capture_output=True); kind,hs=('replace',hashlib.sha1(h.stdout).hexdigest()) if h.returncode==0 else ('add','')   # a header that stands at the base is replaced, not added
    if f not in t: open(p,'a').write(('' if t.endswith('\n') else '\n')+'\t'.join([f,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+f,kind,hs])+'\n')
P
git checkout -q -- .; git checkout -q --detach $B; for f in $NEW; do [ -e $f ] && echo "header still there"; done
for d in $L/b/$K $KITS/$K; do for f in CATALOG_EDITS ORACLE_EDITS DESCRIPTIVE LABELS MANIFEST_RELABEL NOHOME_BOOK HOME_CHANGE OPEN_CALLERS; do [ -s $I/$f.tsv ] && cp $I/$f.tsv $d/; done; [ -s $I/DIFFCOPY_OK.txt ] && cp $I/DIFFCOPY_OK.txt $d/; [ -s $I/RESIDUAL_ADD.txt ] && { sed -i "/^$/d" $d/RESIDUAL_OK.tsv; cat $I/RESIDUAL_ADD.txt >> $d/RESIDUAL_OK.tsv; }; done; mkdir -p $KITS/$K/logs; cp $I/HAND.tsv $KITS/$K/logs/
python3 $L/tools/anontab.py $L/b/$K $KITS/$K
bash $L/tools/post_cb.sh $K ${B:0:10} "$2" $3 > $L/$K.post.log 2>&1; tail -4 $L/$K.post.log; tail -2 $L/$K.pk5.txt; bash $L/tools/sd_cb.sh $K | tail -2; echo "CHAINDONE $K $B"
