#!/bin/bash
# replay_gate.sh WT PATCHED_KIT_DIR OUTROOT NAME COMMIT KIT [repl]
#   Runs the real shared gate (land_check.sh with N4_TOOLS2) on KIT (a plan3 kit name) at COMMIT in the worktree WT, with OUT under
#   OUTROOT/NAME. The patched coordinator/kit folder (land_check.sh + helpers, taken from the patched tip) is overlaid on the checkout,
#   because the patch is written against the tip (the overlay is logged). `repl` turns N1_E1C's two case renames (0x009000F2,
#   0x00900517: add new-case + delete old-case) into same-path replaces of the old files, and drops their Source / TestSource catalog
#   edits: the advisor's test that step 4 (strict leaf, --with-includers) stops on 0x0090010E / 0x00900533 when the kind is `replace`.
#   The tree is restored afterwards (reset --hard, clean of the paths the gate writes).
set -u -o pipefail
WT=$1; PK=$2; OR=$3; NAME=$4; C=$5; KIT=$6; MODE=${7:-}
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S
O=$OR/$NAME; mkdir -p $OR; rm -rf $O; LOG=$OR/$NAME.log
cd $WT; git reset -q --hard; git clean -fdq rebuild tools ghidra_out; git checkout -q -f --detach $C || { echo "checkout $C failed" > $LOG; exit 1; }
P=rebuild/candidates/manual/pending/2026-12-15_plan3; KD=$P/$KIT
{ echo "FABLE_ROOT=$WT  commit=$(git rev-parse --short HEAD)  kit=$KIT  mode=${MODE:-as-committed}"
  [ -f $KD/FILES.tsv ] || { echo "kit folder missing at $C"; exit 1; }
  cp $PK/* tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/ && echo "overlay: coordinator/kit from the patched tip ($(ls $PK | wc -l) files)"
  # (N4_TOOLS3 item-3 measurement) PKALL_OVERLAY: a pk_all.py to use instead of the tree's (the live-self home lookup, PK_LIVE_SELF=1)
  [ -n "${PKALL_OVERLAY:-}" ] && cp $PKALL_OVERLAY tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py && echo "overlay: pk_all.py from $PKALL_OVERLAY (PK_LIVE_SELF=${PK_LIVE_SELF:-0})"
  # the tip gate reads rebuild/oracles/nohome_copies.tsv (N1_TOOLS3); a tree older than that table gets its header only (no bookings then)
  [ -f rebuild/oracles/nohome_copies.tsv ] || { printf 'symbol\tshape\tsource\tnote\n' > rebuild/oracles/nohome_copies.tsv
    git add rebuild/oracles/nohome_copies.tsv; git -c user.name=replay -c user.email=replay@localhost commit -q -m 'replay overlay (local, never pushed)'
    echo "overlay: header-only rebuild/oracles/nohome_copies.tsv, committed locally in the detached replay checkout (the table is newer than this commit)"; }
  if [ "$MODE" = repl ]; then
    RK=$P/${KIT}_REPL; rm -rf $RK; cp -r $KD $RK; KD=$RK
    python3 - $RK <<'PY'
import os, sys, hashlib, shutil
k = sys.argv[1]; L = open(k + '/FILES.tsv').read().splitlines(); out = [L[0]]
for l in L[1:]:
    q = l.split('\t'); p = q[0]
    if ('009000f2' in p or '00900517' in p) and 'scalardeletingdestructor' in p.lower():
        if q[4] == 'delete': continue                      # the old path stays, replaced below
        old = p.replace('_ScalarDeletingDestructor_', '_scalardeletingdestructor_')
        src = os.path.join(k, 'stage', p); dst = os.path.join(k, 'stage', old); os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy(src, dst)
        q[0] = old; q[3] = os.path.join(k, 'stage', old); q[4] = 'replace'; q[5] = hashlib.sha1(open(old, 'rb').read()).hexdigest()
        print('repl', old); l = '\t'.join(q)
    out.append(l)
open(k + '/FILES.tsv', 'w').write('\n'.join(out) + '\n')
c = [l for l in open(k + '/CATALOG_EDITS.tsv').read().splitlines()
     if not (l.split('\t')[0] in ('009000f2', '00900517') and l.split('\t')[1] in ('Source', 'TestSource'))]
open(k + '/CATALOG_EDITS.tsv', 'w').write('\n'.join(c) + '\n'); print('catalog edits kept', len(c) - 1)
PY
  fi
  nice -n 10 bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh $KD $O 2>&1 | tail -60
  echo "INCLUDE_GATE.txt (not-carried / flagged / summary lines):"; grep -vP '\tcarried$' $O/INCLUDE_GATE.txt 2>/dev/null | cut -c1-300 | head -20
  [ -f $O/STEPS.tsv ] && cut -f1 $O/STEPS.tsv | tr '\n' ' '; echo
} > $LOG 2>&1
cd $WT; git reset -q --hard; git clean -fdq rebuild tools ghidra_out
echo "$NAME: $(grep -m1 -E 'CHAIN_STOP|GATES_PASS' $LOG || echo no-verdict)"
