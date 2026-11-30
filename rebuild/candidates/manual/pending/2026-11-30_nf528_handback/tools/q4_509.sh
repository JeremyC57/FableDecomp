#!/usr/bin/env bash
# q4_509.sh: NF510 serial jobs: name_gate of O1 (the F2B unit owner, R500-3), then the tracker dry runs OFnd (O1 + F2B without the
# DESCRIPTIVE line) and D8S.
: ${S:?}; W=$S/w22/agentNF528; cd $W; export S PYTHONDONTWRITEBYTECODE=1
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP
python3 tools/namegate505.py O1 > work/ng_O1.out 2>&1
bash tools/q3_509.sh OFnd O1 $W/work/bnd/F2B > work/q3_OFnd.out 2>&1
bash tools/q3_509.sh D8S D8S > work/q3_D8S.out 2>&1
echo done > work/q4_509.done
