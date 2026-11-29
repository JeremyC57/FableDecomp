S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF488; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
timeout 1800 python3 - $(cat work/b_rows.txt) <<'PY' > work/bcheck/compile.log 2>&1
import sys; sys.path.insert(0, 'tools'); import nf
for a in sys.argv[1:]:
    for tag, p in (('BH', nf.src_of(a)), ('BN', str(nf.A) + '/work/bcheck/%s.cpp' % a)):
        st, leaf, fl, obj, wd = nf.compile_one(a, p, tag); print(a, tag, getattr(st, 'name', st), obj.exists(), flush=True)
PY
python3 tools/bcheck488.py cmp $(cat work/b_rows.txt) > work/bcheck/cmp.log 2>&1
echo done > work/bcheck/done
