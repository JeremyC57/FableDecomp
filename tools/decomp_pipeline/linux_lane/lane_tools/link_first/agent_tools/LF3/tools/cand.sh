#!/bin/bash
source /tmp/claude-0/s/998039617953/scratchpad/p9_lf3.env; cd $T
for a in "$@"; do n=$(grep -P "^$a\t" $S/p9_lf3/w/ref_binder_pdb.tsv | cut -f3); [ -z "$n" ] && n=$(grep -P "^$a\t" $LF/BY_ADDRESS2.tsv | cut -f6)
f=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp 2>/dev/null | head -1); echo "=== $a  $n"
echo "  egor: $(grep -F "$n" ghidra_out/egor_pdb_names.tsv | awk -F'\t' -v n="$n" '$2==n{print $1}' | tr '\n' ' ')  fw: $(grep -F "$n" ghidra_out/fablewin_pdb_names.tsv | awk -F'\t' -v n="$n" '$2==n{print $1}' | tr '\n' ' ')"
cls=$(echo "$n" | sed -E 's/^\?[^@]+@([^@]+)@.*/\1/'); echo "  hdr: $(ls rebuild/include/engine/$cls.h rebuild/include/engine/*_$cls.h 2>/dev/null | tr '\n' ' ')  bytes: $(python3 -c "
import os;b=open(os.environ['FABLE_EXE'],'rb').read();a=0x$a;print(b[a-0x400000:a-0x400000+20].hex())")"
grep -v '^\s*//' $f | grep -v '^\s*$' | head -${N:-14} | sed 's/^/    /'; done
