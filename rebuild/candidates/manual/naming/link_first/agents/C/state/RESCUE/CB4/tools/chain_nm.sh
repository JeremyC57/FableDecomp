# chain_nm.sh: C_SCRIPTNAMES_1 in wt_cb4_t. The builder takes no new header, so CQ_HeroSoulsMotherScript.h (only it) is one LOCAL throwaway commit (route of B; never pushed; dropped after the build); pre-check, tests and gate run on plain FullDecomp; FILES.tsv adds the header.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/t.sh; cd $W; K=C_SCRIPTNAMES_1; I=$L/in/$K; NEW=rebuild/include/engine/CQ_HeroSoulsMotherScript.h
git checkout -q -- .; git checkout -q --detach origin/FullDecomp; B=$(git rev-parse HEAD); echo "$K base ${B:0:10}"
python3 $L/g00/gen_hdr.py || exit 1; python3 $L/g00/gen_src.py || exit 1
cp $L/g00/inc/engine/CQ_HeroSoulsMotherScript.h $NEW; git add -- $NEW; git -c user.name=cb3 -c user.email=cb3@localhost commit -q -m "THROWAWAY (never pushed): new header for $K" -- $NEW || exit 1
ENVF=$L/t.sh bash $L/tools/mk.sh $K $I/KIT.tsv $I/MODEL.tsv "python3 $L/tools/apnm.py" --hand $I/HAND.tsv --headers > $L/$K.build.log 2>&1; tail -4 $L/$K.build.log
grep -q "^BUILT" $L/$K.build.log || { cd $W; git checkout -q -- .; git checkout -q --detach $B; echo "BUILD STOP $K"; exit 1; }
for d in $L/b/$K $KITS/$K; do grep "^?CLandscapeBackgroundPatch_vector" $KITS/${K}_v1/RESIDUAL_OK.tsv >> $d/RESIDUAL_OK.tsv; mkdir -p $d/logs; cp $KITS/${K}_v1/logs/residual_*.txt $d/logs/; done
bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1; tail -3 $L/$K.step6.txt; [ -s $L/b/$K/VT_ACCEPT.tsv ] && python3 $L/tools/vtsay.py $K
python3 - $NEW <<'P'
import sys,os,hashlib,shutil
f=sys.argv[1]
for d in (os.environ['L']+'/b/C_SCRIPTNAMES_1',os.environ['KITS']+'/C_SCRIPTNAMES_1'):
    b=open(f,'rb').read(); q=d+'/stage/'+f; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(b)
    p=d+'/FILES.tsv'; t=open(p).read()
    if f not in t: open(p,'a').write(('' if t.endswith('\n') else '\n')+'\t'.join([f,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+f,'add',''])+'\n')
P
cd $W; git checkout -q -- .; git checkout -q --detach $B; [ -e $NEW ] && echo "header still there"
bash $L/tools/post.sh $K ${B:0:10} "names of 42 script entity functions" $L/notes_names1.txt > $L/$K.post.log 2>&1; tail -4 $L/$K.post.log; tail -2 $L/$K.pk5.txt; echo "CHAINDONE $K $B"
python3 $L/tools/leftn.py C_SCRIPTNAMES_1 $L/left_names1.txt; python3 $L/tools/readme_nm.py ${B:0:10} && python3 $L/tools/srch.py $K | tail -1
bash $L/tools/sd.sh $K | tail -1; bash $L/tools/sel.sh $K | tail -2; python3 $L/tools/small.py $K ${B:0:10} | cut -c1-300
