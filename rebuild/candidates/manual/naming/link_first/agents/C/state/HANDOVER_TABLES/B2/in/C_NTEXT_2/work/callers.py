import sys,struct,os
S='SCRATCH'
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; oh=pe+24+struct.unpack_from('<H',X,pe+20)[0]
SE=[struct.unpack_from('<8s4I',X,oh+40*i) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
_,vs,va,rs,rp=SE[0]
for a in sys.argv[1:]:
    t=int(a,16); out=[]
    for i in range(rp,rp+rs-5):
        if X[i] in(0xe8,0xe9):
            v=0x400000+va+i-rp
            if (v+5+struct.unpack_from('<i',X,i+1)[0])&0xffffffff==t: out.append('%08x'%v)
    p=struct.pack('<I',t); j=X.find(p); 
    print(a,'calls',out,'word at',j)
