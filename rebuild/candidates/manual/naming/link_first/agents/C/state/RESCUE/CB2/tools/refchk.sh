# refchk.sh KIT HOME SYMBOL : for every row of DIFFCOPY_REF.tsv the gate's own question about a differing copy (harmless_copy.py check), asked on the objects of the
# pre-check; in wt_cb2_h with the kit's stage files copied in, the tree is put back at the end. Result r/KIT/refchk.out: per row the answer, then REFCHK rows N yes N.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; HO=$2; Y=$3; R=$L/r/$K; D=$S/codex_review/kits/$K; . $L/e.sh; W=$S/wt_cb2_h; export W FABLE_ROOT=$W FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; cd $W || exit 1
LTT=tools/decomp_pipeline/linux_lane/lane_tools; H=$R/hc; B=$L/w_$K/$K/_work/obj; mkdir -p $H; : > $R/refchk.out; yes=0; n=0
[ -z "$(git status --short | head -1)" ] || { echo "REFCHK STOP tree not clean" >> $R/refchk.out; exit 1; }
cp -r $D/stage/. $W/
h=$(git ls-files rebuild/src | grep _$HO.cpp); fl=$(python3 - $HO <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); i=t.index("Address = '%s'"%sys.argv[1]); b=t[i:t.index('    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); python3 -I $LTT/c32x/fx/cc.py $h $H/home.obj -I$W/rebuild/include $fl > $H/home.log 2>&1
for a in $(awk -F'\t' -v h=$HO '$1==h{print $2}' $D/DIFFCOPY_REF.tsv | sort -u); do n=$((n+1)); o=$B/$a.new.obj; leaf=$(awk -F'\t' -v a=$a '$1==a{print $2; exit}' rebuild/oracles/self_symbols.tsv); [ -n "$leaf" ] || leaf=$(grep -m1 -hoE '^// Leaf: *\S+' $(git ls-files rebuild/src | grep _$a.cpp) | sed 's/.*Leaf: *//')
 python3 -I -B $LTT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $H/$a.pk 2>&1; if python3 -B $LTT/coordinator/kit/harmless_copy.py check $D $a $HO "$Y" $o $H/$a.pk $H/home.obj > $H/$a.ans 2>&1; then yes=$((yes+1)); echo "$a yes $(tail -1 $H/$a.ans)" >> $R/refchk.out; else echo "$a NO $(tail -2 $H/$a.ans | tr '\n' ' ')" >> $R/refchk.out; fi; done
git checkout -q -- rebuild; git status --short | head -3 >> $R/refchk.out; echo "REFCHK rows $n yes $yes" >> $R/refchk.out
