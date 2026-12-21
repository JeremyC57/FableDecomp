#!/bin/bash
# hdrmodel_test.sh [REPO_ROOT] (default: this checkout) : hdr_gate.py check on a one-row synthetic kit whose row gains SHARED_HEADER_AVAILABLE CManager.
# Case 1: the kit's LOCAL_MODEL_CLEANUP.tsv lists (00400010, CManager) -> exit 0 and "owner cleanup exception" printed.
# Case 2: same kit without that line -> exit 1 (HDR_GATE STOP). Uses a throwaway git repo whose HEAD holds the row's old text.
set -u
ROOT=${1:-$(git -C "$(dirname "$0")" rev-parse --show-toplevel)}; HG=$ROOT/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/hdr_gate.py
R=$(mktemp -d); cd $R; git init -q .; git config user.email t@t; git config user.name t
mkdir -p tools rebuild/src/compiled/00/40 kit; ln -s $ROOT/tools/decomp_pipeline tools/decomp_pipeline; ln -s $ROOT/rebuild/include rebuild/include
printf "\$entries = @(\n    [pscustomobject]@{\n        Address = '0x00400010'\n        Source = '00/40/t_00400010.cpp'\n        Module = 'NUISystem_CManager'\n    }\n)\n" > rebuild/build_candidates.ps1
P=rebuild/src/compiled/00/40/t_00400010.cpp
printf '// Leaf: f\nint f() { return 0; }\n' > $P; git add -A >/dev/null; git commit -qm head
printf '// Leaf: f\nclass CManager { public: int a; };\nint f() { CManager m; m.a = 0; return m.a; }\n' > $P
printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n%s\t-\t3\t-\tadd\t-\n' $P > kit/FILES.tsv
python3 $HG snap kit snap.json >/dev/null || { echo "TEST ERROR: snap failed"; exit 2; }
printf 'address\tclass\theader\n00400010\tCManager\tengine/NUISystem_CManager.h\n' > kit/LOCAL_MODEL_CLEANUP.tsv
out1=$(python3 $HG check kit snap.json); rc1=$?
printf 'address\tclass\theader\n' > kit/LOCAL_MODEL_CLEANUP.tsv
out2=$(python3 $HG check kit snap.json); rc2=$?
ok=1
[ $rc1 = 0 ] && echo "$out1" | grep -q "owner cleanup exception" && echo "PASS case 1 (listed class allowed, printed)" || { echo "FAIL case 1 rc=$rc1"; echo "$out1"; ok=0; }
[ $rc2 = 1 ] && echo "$out2" | grep -q "HDR_GATE STOP" && echo "PASS case 2 (unlisted class stops)" || { echo "FAIL case 2 rc=$rc2"; echo "$out2"; ok=0; }
cd /; rm -rf $R; [ $ok = 1 ]
