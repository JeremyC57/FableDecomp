# hchk.sh : harmless_copy.py check for every row of the draft C_STREAMCTOR_1, in wt_cb2_h with the draft's stage files copied in; the tree is put back at the end
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_STREAMCTOR_1; R=$L/r/$K; D=$S/codex_review/kits/$K; . $L/e.sh; W=$S/wt_cb2_h; export W FABLE_ROOT=$W FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; cd $W
LTT=tools/decomp_pipeline/linux_lane/lane_tools; Y='??_GCMemoryDataInputStream@@UAEPAXI@Z'; H=$R/hc; mkdir -p $H; : > $R/hchk.out
cp -r $D/stage/. $W/
h=$(git ls-files rebuild/src | grep _00485420.cpp); fl=$(python3 - <<'P'
import re
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); i=t.index("Address = '00485420'"); b=t[i:t.index('    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); python3 -I $LTT/c32x/fx/cc.py $h $H/home.obj -I$W/rebuild/include $fl > $H/home.log 2>&1
for a in $(cat $R/in.txt); do leaf=$(awk -F'\t' -v a=$a '$1==a{print $2; exit}' rebuild/oracles/self_symbols.tsv); [ -n "$leaf" ] || leaf=$(grep -m1 -oE '^// Leaf: *\S+' $R/e/$a.cpp | sed 's/.*Leaf: *//')
 cp $R/e/00993b50.obj $H/$a.obj; python3 -I -B $LTT/pk_all/pk_all.py $H/$a.obj $a "--leaf=$leaf" --tsv > $H/$a.pk 2>&1; python3 -B $LTT/coordinator/kit/harmless_copy.py check $D $a 00485420 "$Y" $H/$a.obj $H/$a.pk $H/home.obj >> $R/hchk.out 2>&1; done
git checkout -q -- rebuild; git status --short | head -3 >> $R/hchk.out; echo HCHK_DONE >> $R/hchk.out
