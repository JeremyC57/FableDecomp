#!/bin/bash
# cdiff.sh <objA> <objB>: per-COMDAT function body compare (disassembly with relocations, addresses stripped); prints changed / only-in lines
d=$(mktemp -d -p /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF50/x)
for k in a b; do o=$1; [ $k = b ] && o=$2; mkdir -p $d/$k
llvm-objdump -d -r --no-show-raw-insn --x86-asm-syntax=intel $o | awk -v D=$d/$k '/^[0-9a-f]+ <.*>:$/{n=$0; sub(/^[0-9a-f]+ </,"",n); sub(/>:$/,"",n); f=D"/"NR; print n > (D"/names"); print f"\t"n >> (D"/idx"); next} f!="" && NF{l=$0; sub(/^ *[0-9a-f]+:\s*/,"",l); gsub(/<[^>]*>/,"",l); gsub(/0x[0-9a-f]+/,"X",l); print l > f}' 
done
python3 - $d <<'PY'
import sys,os
d=sys.argv[1]
def load(k):
    r={}
    for line in open(f"{d}/{k}/idx"):
        f,n=line.rstrip("\n").split("\t",1)
        r[n]=open(f).read() if os.path.exists(f) else ""
    return r
a,b=load("a"),load("b")
for n in sorted(set(a)|set(b)):
    if n not in a: print("ONLY_B",len(b[n].splitlines()),n[:150])
    elif n not in b: print("ONLY_A",len(a[n].splitlines()),n[:150])
    elif a[n]!=b[n]: print("CHANGED",len(a[n].splitlines()),"->",len(b[n].splitlines()),n[:150])
print("same:",sum(1 for n in a if n in b and a[n]==b[n]))
PY
rm -rf $d
