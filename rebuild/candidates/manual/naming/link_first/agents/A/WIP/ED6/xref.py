"""xref.py ADDR.. : direct call/jmp sites (E8/E9/jcc) and dword references in Fable.exe, with the landed row they stand in"""
import sys,struct,bisect,os; sys.path.insert(0,'.')
from base import *
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; n=struct.unpack_from('<H',X,pe+6)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]
SE=[struct.unpack_from('<8sIIII',X,so+40*i) for i in range(n)]
F=sorted(int(l.split('\t')[0],16) for l in open(W+'rebuild/manifest/functions.tsv',errors='replace') if re.match('[0-9a-f]{8}\t',l))
def fn(v): 
    a='%08x'%F[bisect.bisect_right(F,v)-1]; return a+' '+(P.get(a+'#self','') or '-')[:110]
for q in sys.argv[1:]:
    t=int(q,16); print('##',q)
    for nm,vs,va,rs,rp in SE:
        d=X[rp:rp+rs]; b=va+0x400000
        if nm.startswith(b'.text'):
            for op in (b'\xe8',b'\xe9'):
                i=d.find(op)
                while i>=0:
                    if i+5<=len(d) and (b+i+5+struct.unpack_from('<i',d,i+1)[0])&0xffffffff==t: print('  %s %08x in %s'%('call' if op==b'\xe8' else 'jmp',b+i,fn(b+i)))
                    i=d.find(op,i+1)
        w=struct.pack('<I',t); i=d.find(w)
        while i>=0: print('  dword %08x %s'%(b+i,fn(b+i) if nm.startswith(b'.text') else nm.rstrip(b'\0').decode())); i=d.find(w,i+1)
