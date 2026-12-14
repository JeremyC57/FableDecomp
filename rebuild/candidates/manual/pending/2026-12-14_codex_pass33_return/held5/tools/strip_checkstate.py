# strip_checkstate.py <landed row .cpp> <out .cpp> : remove the row's own same-TU body of CSoundEvent::CheckState (0x00C20720 becomes a row of its
# own in the Option S unit 0x00C213C0); the member declaration stays. Removes the `#pragma auto_inline(off/on)` pair when nothing else is left
# between them, and the comment lines directly above that only introduce the stand-in.
import sys,re
s=open(sys.argv[1],encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'; L=s.split(nl)
i=[k for k,l in enumerate(L) if re.match(r'\s*(__declspec\(noinline\)\s+)?void\s+CSoundEvent::CheckState\s*\(',l)]
assert len(i)==1,(sys.argv[1],i); i=i[0]
depth=0; j=i; seen=False
while True:
    depth+=L[j].count('{')-L[j].count('}'); seen=seen or '{' in L[j]
    if seen and depth==0: break
    j+=1
a,b=i,j
if L[a-1].strip()=='#pragma auto_inline(off)' and L[b+1].strip()=='#pragma auto_inline(on)':
    a-=1; b+=1
    while L[a-1].lstrip().startswith('//') and not L[a-1].lstrip().startswith('// Leaf') and a-1>20: a-=1
    L[a:b+1]=['// CheckState 0x00C20720 is a row of its own (Option S unit 0x00C213C0); this row only declares it.']
else:
    L[a:b+1]=[]
open(sys.argv[2],'w',encoding='utf-8',newline='').write(nl.join(L))
