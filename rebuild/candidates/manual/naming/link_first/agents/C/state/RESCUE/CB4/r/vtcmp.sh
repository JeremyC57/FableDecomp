# vtcmp.sh OBJ TABLEVA N : slots of the largest vftable in OBJ beside retail address and landed name
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; source $L/cb.sh
objdump -r $1 | awk '/OFFSET/{n++} / dir32/{print n, $1, $3}' | awk '{c[$1]++; l[$1]=l[$1] $2" "$3"\n"} END{for(k in c) if(c[k]>m){m=c[k];b=k}; printf "%s", l[b]}' > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/vt.o
python3 $L/r/slots.py $2 $3 > $L/r/vt.r
python3 - <<'P'
import re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/'
o={int(l.split()[0],16)//4:l.split()[1] for l in open(L+'vt.o') if l.strip()}
for l in open(L+'vt.r'):
    c=l.split(None,2); i=int(c[0]); r=c[2].strip()
    if i not in o: print(i,c[1],r[:80],'<> MISSING'); continue
    x=o[i]; f=lambda s: s[:40] if s!='-' else '-'
    if r!=x: print(i,c[1],r[:90],'<>',x[:100])
P
