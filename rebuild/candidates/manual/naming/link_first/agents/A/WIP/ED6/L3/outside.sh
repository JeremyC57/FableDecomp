#!/bin/bash
# outside.sh : the four unwind rows over CodaContext.cpp's unit whose text the kit does not change, graded with pk_all/one.py on the texts of the built kit and their own flags of the catalog (strict leaf); the tree goes back afterwards
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/keep/ED6/e.sh; unset ED6W; T=$S/wt_ed2; export W=$T FABLE_ROOT=$T LANDVERIFY_STRICT_LEAF=1; source $S/wine/env.sh; export FABLE_EXE
[ -z "$(git -C $T status --porcelain -- rebuild tools ghidra_out docs)" ] || { echo "tree not clean"; exit 1; }
cp -r $S/codex_review/kits/C_ONE_LEFT3/stage/. $T/; cd $T
for a in 01214fe0 01215020 01215040 01215060; do
  p=$(ls rebuild/src/compiled/*/*/*_$a.cpp); f=$(python3 - $a <<'P'
import re,sys
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S):
    if "Address = '%s'"%sys.argv[1] in b.lower().replace('address','Address'):
        m=re.search(r"CompilerFlags = (.*)",b); print(' '.join(x for x in re.findall(r"/[A-Za-z0-9_\-]+",m[1]) if x not in('/O2','/Oy','/W3')) if m else '')
P
); echo "== $a  file unchanged by the kit: $(git diff --quiet -- $p && echo yes || echo NO)  flags of the catalog on top of the base: ${f:--}"
  nice -n 10 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py $p $a $S/lanes/ED2/one_$a $f 2>&1 | grep -v "^ *IDENT\b" | cut -c1-260
done
W=$T bash $S/keep/ED2/restore.sh > /dev/null 2>&1; git -C $T status --porcelain | head -3; echo OUTSIDE END
