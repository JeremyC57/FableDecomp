#!/usr/bin/env bash
# census_cpmi.sh (NF514 item 2): the compiled census (ref_scan505: every landed row whose text names CPhysicsMeshInfo, compiled at HEAD,
# object symbol tables read) of the old ??1 spelling, the new ??1, ??_7, ??_G and ??0 of CPhysicsMeshInfo. No lock (compile-only census).
: ${S:?}; W=$S/w22/agentNF514
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot python3 -u $W/tools/ref_scan505.py $W/work/rs_CPMI $W/work/refscan_CPMI_syms.txt --cap 150 > $W/work/rs_CPMI.log 2>&1
echo done > $W/work/census_cpmi.done
