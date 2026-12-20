# identscan.py ADDR LEN : every .text body identical to ADDR..+LEN (E8/E9 rel32 compared by absolute target)
import sys, struct, os
exe=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; oh=struct.unpack_from('<H',exe,pe+20)[0]
for i in range(ns):
    o=pe+24+oh+40*i
    if exe[o:o+5]==b'.text': vs,va,rs,ro=struct.unpack_from('<IIII',exe,o+8); va+=0x400000; text=exe[ro:ro+rs]
a=int(sys.argv[1],16); n=int(sys.argv[2])
def norm(a):
    b=text[a-va:a-va+n]; out=[]; k=0
    while k<n:
        if b[k] in (0xE8,0xE9) and k+5<=n: out.append(('C',a+k+5+struct.unpack_from('<i',b,k+1)[0])); k+=5
        else: out.append(b[k]); k+=1
    return out
ref=norm(a); first=next(i for i,x in enumerate(ref) if not isinstance(x,int)) if any(not isinstance(x,int) for x in ref) else n
pat=text[a-va:a-va+min(first,16)]; hits=[]; s=0
while True:
    j=text.find(pat,s)
    if j<0: break
    if norm(va+j)==ref: hits.append('%08x'%(va+j))
    s=j+1
print(sys.argv[1], 'len', n, 'identical:', hits)
