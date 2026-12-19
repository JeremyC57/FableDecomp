import sys,re
L=[l.rstrip('\n') for l in open(sys.argv[1])]
out=[];i=0;n=len(L)
EPI=sys.argv[2] if len(sys.argv)>2 else None
while i<n:
    l=L[i]
    if 'IsActiveThreadTerminating' in l and i+3<n and 'je ' in L[i+3]:
        # skip to the jmp to epilogue
        j=i+4
        while j<n and not re.search(r'jmp 0x',L[j]): j+=1
        out.append(l.split()[0]+' T'); i=j+1; continue
    # drop the 'mov ecx,[ebp-0x22c]' before T
    out.append(l); i+=1
# second pass: remove obvious noise
res=[]
for l in out:
    s=l.split(' ',1)[1] if ' ' in l else l
    if re.match(r'(mov (e\wx), dword ptr \[ebp - 0x22c\]|mov e\wx, dword ptr \[e\wx \+ 4\]$|mov e\wx, dword ptr \[e\wx\]$|movzx|mov byte ptr \[ebp - 4\]|mov dword ptr \[ebp - 4\])',s): continue
    res.append(l)
print('\n'.join(res))
