#!/usr/bin/env bash
# probeall526.sh <rowsdir> <tag> <addr...>: probe524.sh on each row source, sequentially (one VC7.1 compile at a time); output per row.
: ${S:?}; W=$S/w22/agentNF530; d=$1; t=$2; shift 2; mkdir -p $W/work/probe_$t
for a in "$@"; do bash $W/tools/probe524.sh $d/$a.cpp $a $t > $W/work/probe_$t/$a.txt 2>&1; done
echo ALLDONE > $W/work/probe_$t/done
