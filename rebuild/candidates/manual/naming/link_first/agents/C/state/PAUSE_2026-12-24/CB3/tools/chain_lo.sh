# chain_lo.sh KIT: C_LEFTOVER_1 / _2 (B's hand-over) in wt_cb3: CompilerFlags of CATALOG_EDITS.tsv as a LOCAL throwaway commit (never pushed, dropped after the build), git apply of B's patch, build, step 6, the author's record files, post checks
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; cd $W; K=$1; I=$L/in/$K
git checkout -q -- .; git checkout -q --detach origin/FullDecomp-C; B=$(git rev-parse HEAD); echo "$K base ${B:0:10}"; git apply --check $I/edit.patch || { echo "PATCH STOP $K"; exit 1; }
if grep -q CompilerFlags $I/CATALOG_EDITS.tsv; then python3 - $I/CATALOG_EDITS.tsv <<'P' || exit 1
import sys,os
sys.path.insert(0,os.environ['LT']+'/coordinator/kit'); import catalog_edits as C
p='rebuild/build_candidates.ps1'; R=[r for r in C.rows(sys.argv[1]) if r['field']=='CompilerFlags']; raw=open(p,'rb').read(); bom=raw[:3]==b'\xef\xbb\xbf'
t=C.edit(raw.decode('utf-8-sig'),R); open(p,'wb').write(('\ufeff' if bom else '').encode()+t.encode('utf-8')); print('flags of',[r['address'] for r in R])
P
git -c user.name=cb3 -c user.email=cb3@localhost commit -q -m "THROWAWAY (never pushed): CompilerFlags of $K" -- rebuild/build_candidates.ps1 || exit 1; fi
ENVF=$L/cb.sh bash $L/tools/mk.sh $K $I/KIT.tsv $I/MODEL.tsv "git apply $I/edit.patch && echo applied" --hand $I/HAND.tsv --headers > $L/$K.build.log 2>&1; tail -12 $L/$K.build.log | cut -c1-400
grep -q "^BUILT" $L/$K.build.log || { git checkout -q -- .; git checkout -q --detach $B; echo "BUILD STOP $K"; exit 1; }
bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1; tail -5 $L/$K.step6.txt; [ -s $L/b/$K/VT_ACCEPT.tsv ] && python3 $L/tools/vtsay.py $K
git checkout -q -- .; git checkout -q --detach $B
for d in $L/b/$K $KITS/$K; do for f in CATALOG_EDITS DESCRIPTIVE LABELS MANIFEST_RELABEL; do [ -s $I/$f.tsv ] && cp $I/$f.tsv $d/; done
 [ -f $I/OPT_OUT.tsv ] && while IFS= read -r l; do [ -n "$l" ] && ! grep -q "^${l%%	*}	" $d/OPTION_S.tsv && echo "$l" >> $d/OPTION_S.tsv; done < $I/OPT_OUT.tsv; done
bash $L/tools/post_cb.sh $K ${B:0:10} "B's hand-over" $L/notes_tch.txt > $L/$K.post.log 2>&1; tail -4 $L/$K.post.log; tail -12 $L/$K.pk5.txt; bash $L/tools/sd_cb.sh $K | tail -2; echo "CHAINDONE $K $B"
