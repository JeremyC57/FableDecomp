# exefind.py OBJ SUBSTR: addresses in Fable.exe whose bytes equal the object's function with SUBSTR in its name (relocated fields left open)
import sys,os,struct,re; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns,=struct.unpack_from('<H',E,pe+6); so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
s,y=DC.read(sys.argv[1])
for k,i in DC._key(s).items():
    if sys.argv[2] in str(k[2]) and s[i].get('raw'):
        d=s[i]['raw']; m=set()
        for o,j,t in s[i]['rel']: m|=set(range(o,o+4))
        p=b''.join(b'.' if n in m else re.escape(d[n:n+1]) for n in range(len(d)))
        r=[]
        for q in range(ns):
            vs,va,rs,ro=struct.unpack_from('<IIII',E,so+40*q+8)
            r+=[hex(0x400000+va+x.start()) for x in re.finditer(p,E[ro:ro+rs],re.S)]
        print(k[2][:90],len(d),'found',len(r),r[:8])
