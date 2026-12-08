#!/bin/bash
# probe.sh <W> <src.cpp> <tag> [flags...] -- compile only (diagnostic), print COMDAT sizes and the companion copies vs retail
W=$1; src=$2; tag=$3; shift 3
o=$W/t/p_$tag.obj; rm -f $o
python3 /opt/fable_lane/w22/b1208/00d2d1a0/tools/cc.py $src $o "$@" >/dev/null 2>&1
[ -f $o ] || { echo "$tag COMPILE_FAIL"; exit 0; }
llvm-objdump -t $o | grep -E "^\[.*\(sec +[1-9]" >/dev/null
python3 - "$o" "$tag" <<'PY'
import sys; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); import verify_and_land as V, subprocess, re
o,tag=sys.argv[1],sys.argv[2]
out=subprocess.run([V.OBJDUMP,'-t',o],capture_output=True,text=True).stdout
names=sorted(set(re.findall(r'\(sec\s+[1-9]\d*\).*\(scl\s+[23]\).*0x0+ (\S+)$',out,re.M)))
sz=[]
for n in names:
    if n.startswith('?_M_fill_insert') or n.startswith('?_M_insert_overflow') or n.startswith('??_GCHero'):
        try: b,s,_=V.obj_text(o,n); sz.append(n[:22]+'='+str(len(b)))
        except Exception: pass
print(tag,' '.join(sz))
PY
python3 -I /opt/fable_lane/w22/b1208/00db3fa0/tools/pk_row.py $o $W/t/comp.tsv | sed "s/^/   /" | cut -c1-80
