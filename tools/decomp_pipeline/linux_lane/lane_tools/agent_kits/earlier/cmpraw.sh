#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# cmpraw.sh <obj> <symbol> <retail addr hex> <len dec> [n]: like cmpfn.sh but decodes the raw section bytes ($L label symbols ignored)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
obj=$1; sym=$2; a=$3; n=$4; d=$(dirname $obj)
python3 - "$obj" "$sym" "$d/fn.bin" <<'PY'
import sys,struct
d=open(sys.argv[1],"rb").read(); sym=sys.argv[2]
nsec,=struct.unpack_from("<H",d,2); symoff,nsym=struct.unpack_from("<II",d,8); strtab=symoff+nsym*18; opt,=struct.unpack_from("<H",d,16)
secs=[struct.unpack_from("<8sIIIIIIHHI",d,20+opt+40*i) for i in range(nsec)]
def nm(o):
    r=d[o:o+8]
    if r[:4]==b"\0\0\0\0": off,=struct.unpack_from("<I",r,4); e=d.index(b"\0",strtab+off); return d[strtab+off:e].decode()
    return r.rstrip(b"\0").decode()
S=[];i=0
while i<nsym:
    o=symoff+i*18; S.append((nm(o),)+struct.unpack_from("<Ih",d,o+8)); i+=1+d[o+17]
st=[s for s in S if s[0]==sym][0]; sec=st[2]
ends=[s[1] for s in S if s[2]==sec and s[1]>st[1] and not s[0].startswith("$")]
sz=secs[sec-1][3]; end=min(ends) if ends else sz
raw=secs[sec-1][4]; open(sys.argv[3],"wb").write(d[raw+st[1]:raw+end])
PY
norm() { grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | sed -E 's/ +/ /g; s/0x[0-9a-f]+//g; s/<[^>]*>//g; s/ds://g; s/\s+$//; s/ +$//; s/^(j[a-z]+|call) [0-9a-f]+\s*$/\1/'; }
objdump -D -b binary -m i386 -M intel --no-show-raw-insn $d/fn.bin | norm > $d/new.n
e=$(printf "0x%x" $((0x$a + n)))
objdump -d -M intel --no-show-raw-insn --start-address=0x$a --stop-address=$e "$FABLE_EXE" | norm > $d/ret.n
echo "new $(wc -l < $d/new.n) ret $(wc -l < $d/ret.n) bytes $(stat -c%s $d/fn.bin)"; diff $d/ret.n $d/new.n | head -${5:-30}
