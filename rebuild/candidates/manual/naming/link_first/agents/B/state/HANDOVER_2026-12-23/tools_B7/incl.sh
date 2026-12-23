#!/bin/bash
# incl.sh KDIR HEADER... : every landed row that includes engine/HEADER.h (DEEP="1 2 3": also through shared headers) is compiled at HEAD and with KDIR/header.patch applied; the objects are compared (timestamp masked). W must be clean; it is reset at the end.
source LANEROOT/p9_b7/env2; K=$1; shift; cd $W; [ -z "$(git status --porcelain -- rebuild)" ] || { echo "W not clean"; exit 3; }
O=$K/incl; mkdir -p $O/a $O/b
for h in $*; do t="engine/$h.h"; for r in ${DEEP}; do t="$t $(git grep -l -F -f <(printf 'include "%s"\n' $t) -- rebuild/include | sed 's#^rebuild/include/##')"; t=$(printf '%s\n' $t | sort -u); done
  git grep -l -F -f <(printf 'include "%s"\n' $t) -- rebuild/src/compiled | sed 's/.*_\([0-9a-f]\{8\}\).cpp/\1/'; done | sort -u > $O/rows.txt
echo "rows $(wc -l < $O/rows.txt)"; for a in $(cat $O/rows.txt); do [ -s $O/a/$a.obj ] || bash $S/p9_b7/k30x/one.sh $a $O/a >/dev/null 2>&1; done
git apply $K/header.patch || exit 1; for a in $(cat $O/rows.txt); do [ -s $O/b/$a.obj ] || bash $S/p9_b7/k30x/one.sh $a $O/b >/dev/null 2>&1; done; git reset -q --hard
python3 - $O <<'P'
import sys,struct
O=sys.argv[1]; R=open(O+'/rows.txt').read().split(); d=[];m=[]
def secs(p):   # every section but .debug$S (it holds the object's own path)
    b=open(p,'rb').read(); n,=struct.unpack_from('<H',b,2); o=20+struct.unpack_from('<H',b,16)[0]; S=[]
    for i in range(n):
        h=b[o+40*i:o+40*i+40]; nm=h[:8].rstrip(b'\0'); sz,ptr,rp,lp,nr,nl,ch=struct.unpack_from('<IIIIHHI',h,16); S.append((nm,b'' if nm==b'.debug$S' else b[ptr:ptr+sz] if ptr else b'',b[rp:rp+10*nr] if rp else b'',ch))
    sp,=struct.unpack_from('<I',b,8); return S,b[sp:]
for a in R:
    try: x=secs(O+'/a/%s.obj'%a); y=secs(O+'/b/%s.obj'%a)
    except OSError: m.append(a); continue
    if x!=y: d.append(a)
print('compared',len(R)-len(m),'different (sections, relocations, symbols; .debug$S left out)',d,'not compiled',m)
P
echo INCL_DONE
