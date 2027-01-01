"""homeless.py OBJDIR HEADOBJDIR ROW.. : functions of the new objects that the old one did not have and that no address is bound to: every place in Fable.exe's code with the same bytes (references left open), with the row that owns it, and how many landed objects hold a copy"""
import sys,os,re; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
import struct
q=struct.unpack_from('<I',EXE,0x3c)[0]; ns,oh=struct.unpack_from('<H',EXE,q+6)[0],struct.unpack_from('<H',EXE,q+20)[0]
for i in range(ns):
    h=q+24+oh+40*i
    if EXE[h:h+5]==b'.text': vs,va,rs,rp=struct.unpack_from('<4I',EXE,h+8); D=EXE[rp:rp+rs]; B=0x400000+va; break
seen={}
for a in A[2:]:
    n,o=Ob('%s/%s.obj'%(A[0],a)),Ob('%s/%s.obj'%(A[1],a))
    for f in n.fn:
        if f in o.fn or T.get(f): continue
        seen.setdefault(f,[]).append(a)
        if len(seen[f])>1: continue
        d,R,*_=n.code(f); m=bytearray(d); pat=b''; off={p for p,*_ in R}; i=0
        while i<len(m):
            if i in off: pat+=b'.{4}'; i+=4
            else: pat+=re.escape(bytes(m[i:i+1])); i+=1
        H=[B+x.start() for x in re.finditer(pat,D,re.S)]; ST=[h for h in H if h%16==0 or D[h-B-1] in(0xCC,0x90,0xC3)]
        print(f[:130],'| %d bytes'%len(d),'| equal bytes at %d places, %d could start a function:'%(len(H),len(ST)),' '.join('%08x'%h for h in ST[:12]))
print(); [print(f[:110],' '.join(r)) for f,r in seen.items()]
