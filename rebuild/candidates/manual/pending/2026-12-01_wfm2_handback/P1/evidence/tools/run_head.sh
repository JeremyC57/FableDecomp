#!/usr/bin/env bash
P=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfm2/P1
for c in $P/work/head_chunk_*; do $P/work/tools/landed.sh $(basename $c) $(cat $c); done; echo HEADDONE
