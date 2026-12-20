#!/bin/bash
# cand.sh ADDR... : open line, PDB membership, header, bindings, source
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; cd $W
for a in "$@"; do l=$(grep -P "^$a\t" $S/p9_cx1/open.tsv); n=$(echo "$l" | cut -f11); [ -z "$n" ] && n=$(echo "$l" | cut -f9)
f=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp 2>/dev/null | head -1); echo "=== $a  $(echo "$l" | cut -f2,3,4,5,8)"; echo "  want: $n   [cxd $(echo "$l" | cut -f10,12)]"; echo "  left: $(echo "$l" | cut -f13)"
[ -n "$n" ] && echo "  egor: $(awk -F'\t' -v n="$n" '$2==n{print $1}' ghidra_out/egor_pdb_names.tsv | tr '\n' ' ')  fw: $(awk -F'\t' -v n="$n" '$2==n{print $1}' ghidra_out/fablewin_pdb_names.tsv | tr '\n' ' ') egod: $(grep -cF "$n" ghidra_out/egod_carved_names.tsv)"
cls=$(echo "$n" | sed -E 's/^\?[^@]+@([^@]+)@.*/\1/'); echo "  hdr: $(ls rebuild/include/engine/$cls.h rebuild/include/engine/*_$cls.h rebuild/include/libpk/$cls.h 2>/dev/null | tr '\n' ' ')"
echo "  bind:"; awk -F'\t' -v a=$a '$2==a{print "    "$1"  <- "$3}' rebuild/oracles/reloc_bindings.tsv | cut -c1-260 | head -${NB:-8}
echo "  file: $f"; grep -v '^\s*//' $f | grep -v '^\s*$' | head -${N:-16} | sed 's/^/    /'; done
