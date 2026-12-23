#!/bin/bash
# vtpre.sh KITFOLDER : gate step 6 (class tables: vtgate2.py + vtbetter.py) on the TRIAL objects, before a build.
# Needs in KITFOLDER: HAND.tsv (row, old, new, target) and one of these object layouts, <a> = row address:
#   new objects  no/<a>.obj  or  n/<a>.obj  or  g/<a>/<a>.obj ;  HEAD objects  hh/<a>.obj  or  head/<a>.obj  or  h/<a>.obj
#   or, after a build, out/_work/obj/<a>.new.obj and <a>.head.obj
# Optional: VT_GONE.tsv (address, head_table, emitter, emitter_table) with the kit's own lines. Needs W (your clone, HEAD = the base), FABLE_EXE.
# W is only read: the kit's name changes (every HAND.tsv line) go into a temporary copy of reloc_bindings.tsv. Writes KITFOLDER/vtpre/.
# Last line: "VTPRE OK <n> rows with a class table" or "VTPRE FAULTS <n>: <rows>".
K=$(readlink -f "$1"); [ -s "$K/HAND.tsv" ] && [ -n "$W" ] || { echo "Use: W=<clone> vtpre.sh KITFOLDER (with HAND.tsv)"; exit 2; }
O=$K/vtpre; mkdir -p "$O/em"; T=$(mktemp -d "${TMPDIR:-/tmp}/vtpre.XXXXXX"); trap 'rm -rf "$T"' EXIT
C=$T/checks; mkdir -p "$C"; for f in vtgate2.py vtbetter.py; do git -C "$W" show "origin/FullDecomp:tools/decomp_pipeline/linux_lane/lane_tools/coordinator/$f" > "$C/$f" || exit 2; done   # the newest fetched version, as the gate merges FullDecomp
mkdir -p "$T/rebuild/oracles"; for x in "$W"/* ; do [ "$(basename "$x")" = rebuild ] || ln -s "$x" "$T/"; done; for x in "$W"/rebuild/*; do [ "$(basename "$x")" = oracles ] || ln -s "$x" "$T/rebuild/"; done
for x in "$W"/rebuild/oracles/*; do [ "$(basename "$x")" = reloc_bindings.tsv ] || ln -s "$x" "$T/rebuild/oracles/"; done
git -C "$W" show HEAD:rebuild/oracles/reloc_bindings.tsv > "$O/bind_head.tsv" || exit 2
python3 - "$K/HAND.tsv" "$O/bind_head.tsv" "$T/rebuild/oracles/reloc_bindings.tsv" <<'P'
import sys
H,I,O=sys.argv[1:]; Q=[l.split('\t') for l in open(H,encoding='utf-8').read().split('\n') if l.count('\t')>2]; V={(q[1],q[2],q[3].strip()) for q in Q if q[1]!=q[2]}
old={(o,t) for o,n,t in V}; L=[l for l in open(I,encoding='utf-8',errors='replace').read().rstrip('\n').split('\n') if tuple(l.split('\t')[:2]) not in old]
open(O,'w',encoding='utf-8').write('\n'.join(L+['%s\t%s\t-'%(n,t) for n,t in sorted({(n,t) for o,n,t in V})])+'\n')
P
first() { for f in "$@"; do [ -s "$f" ] && { echo "$f"; return; }; done; }
export VTG_HEAD_BINDINGS=$O/bind_head.tsv; R=$( (cut -f1 "$K/HAND.tsv"; [ -s "$K/A.txt" ] && tr -s ' \n' '\n' < "$K/A.txt") | grep -E '^[0-9a-f]{8}$' | sort -u); L=""; BAD=""
for a in $R; do n=$(first "$K/no/$a.obj" "$K/n/$a.obj" "$K/g/$a/$a.obj" "$K/out/_work/obj/$a.new.obj"); h=$(first "$K/hh/$a.obj" "$K/head/$a.obj" "$K/h/$a.obj" "$K/out/_work/obj/$a.head.obj")
 [ -n "$n" ] && [ -n "$h" ] || { echo "$a no object (new: ${n:-none}, HEAD: ${h:-none})"; BAD="$BAD $a"; continue; }
 [ "$(llvm-nm "$n" "$h" 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; L="$L $a"
 echo "$h" > "$O/hobj_$a"; cp "$n" "$O/$a.obj"; W=$T python3 -B "$C/vtgate2.py" "$O/$a.obj" > "$O/n_$a.txt" 2>&1; cp "$O/n_$a.txt" "$O/em/vt_$a.txt"; cp "$h" "$O/$a.obj"; W=$T python3 -B "$C/vtgate2.py" "$O/$a.obj" > "$O/h_$a.txt" 2>&1; rm -f "$O/$a.obj"; done
for a in $L; do [ "$(tail -1 "$O/n_$a.txt")" = "GATE2 OK" ] && continue
 cp "$(cat "$O/hobj_$a")" "$O/$a.obj"; VTB_HEAD_OBJ=$O/$a.obj python3 -B "$C/vtbetter.py" $a "$O/h_$a.txt" "$O/n_$a.txt" "$K/VT_GONE.tsv" "$O/em" > "$O/b_$a.txt" 2>&1 && { rm -f "$O/$a.obj"; continue; }
 echo "== $a"; rm -f "$O/$a.obj"; grep STOP "$O/b_$a.txt" | cut -c1-400 || tail -2 "$O/b_$a.txt"; BAD="$BAD $a"; done
[ -z "$BAD" ] && { echo "VTPRE OK $(wc -w <<<"$L") rows with a class table"; exit 0; }; echo "VTPRE FAULTS $(wc -w <<<"$BAD"):$BAD"; exit 1
