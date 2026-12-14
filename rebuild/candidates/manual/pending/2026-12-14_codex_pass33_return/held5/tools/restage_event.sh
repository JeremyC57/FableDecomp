#!/bin/bash
# restage_event.sh <repo at the landing base> <codex33 extract> <out stage dir> : rebuild the CSoundEvent landing's staged files (text only; nothing
# from the package is run). units/eventunit63/FILES.tsv lists the expected sha1 of every file.
#   eventunit63/  Codex's 26 unit sources + 26 tests (owner 0x00C213C0 + 25 thin rows), marks_unit.py, and its AFTER_MERGE.json applied to the repo's
#                 three libpk headers (include/)
#   ev_window/    landed window rows under the merge rule: strip_checkstate.py on the 14 CheckState providers, then EDITS_window.py; plus Codex's
#                 respell unit for 0x00C21C20 (source and test), the one row that is not a merge edit
#   ev_callers/   landed callers outside the window, bindings only (EDITS_window.py)
set -e; R=$1; X=$2; H=$3; T=$(cd "$(dirname "$0")" && pwd); ST=$X/owner-checks/units-nav63/stage/rebuild
mkdir -p $H/eventunit63/rebuild/src/compiled/00 $H/eventunit63/rebuild/tests/00 $H/eventunit63/include/libpk $H/ev_window/rebuild/src/compiled/00/c2 $H/ev_callers
cp -r $ST/src/compiled/00/c2 $H/eventunit63/rebuild/src/compiled/00/; cp -r $ST/tests/00/c2 $H/eventunit63/rebuild/tests/00/
python3 -I $T/marks_unit.py $H/eventunit63
python3 -I - $X/owner-checks/eventunit63/AFTER_MERGE.json $R/rebuild/include $H/eventunit63/include <<'PY'
import json,sys,os,shutil
j=json.load(open(sys.argv[1])); src,dst=sys.argv[2:4]
for r in j:
    d=dst+'/'+r['file']
    if not os.path.exists(d): shutil.copy(src+'/'+r['file'],d)
    s=open(d,encoding='utf-8',newline='').read(); assert s.count(r['old_text'])==1,r['file']
    open(d,'w',encoding='utf-8',newline='').write(s.replace(r['old_text'],r['new_text']))
PY
for a in 00c20850 00c20880 00c20920 00c20950 00c209c0 00c20a20 00c20b00 00c20b50 00c20bb0 00c20ce0 00c20e80 00c21040 00c21560 00c21780; do
  f=$(ls $R/rebuild/src/compiled/00/c2/*_$a.cpp); python3 -I $T/strip_checkstate.py $f $H/ev_window/rebuild/src/compiled/00/c2/$(basename $f); done
(cd $R && python3 -I $T/EDITS_window.py . $H/ev_window $H/ev_callers && python3 -I $T/stage_respell.py . $X/respell $H/ev_window 00c21c20 >/dev/null)
