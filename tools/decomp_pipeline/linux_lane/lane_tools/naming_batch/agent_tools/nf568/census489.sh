#!/usr/bin/env bash
# census489.sh <tag> <cap> [--also a,b]: compiled census (ref_scan489, R487-2 rule, symbol cache) of work/refscan_<tag>_syms.txt into
# work/rs_<tag>, from work/rsroot. Census compiles take no locks. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF568; t=$1; cap=$2; shift 2
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
cd $W/work/rsroot && FABLE_ROOT=$W/work/rsroot timeout 7200 python3 -u $W/tools/ref_scan491.py $W/work/rs_$t $W/work/refscan_${t}_syms.txt --cap $cap "$@" > $W/work/rs_$t.log 2>&1
echo done > $W/work/rs_$t.done
