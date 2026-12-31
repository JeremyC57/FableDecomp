"""dupdef.py STAGE : early 7b. Symbols (code and data) that two objects of the stage define, at least one strongly, new objects (on) against HEAD's (oh)"""
import sys,os,struct,glob,collections
def defs(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; se={}; d={}
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if c==3 and a and v==0 and s>0 and nm[:1]==b'.': se[s]=b[o+32] if struct.unpack_from('<I',b,20+oh+40*(s-1)+36)[0]&0x1000 else 0
        elif c==2 and s>0: d[nm.decode('latin1')]=s
        elif c==2 and s==0 and v>0: d[nm.decode('latin1')]=-1
        i+=1+a
    return {k:(2 if s==-1 else se.get(s,0)) for k,s in d.items()}
st=sys.argv[1]; R={}
for w in('oh','on'):
    D=collections.defaultdict(dict)
    for p in glob.glob('w/%s/%s/obj/*.obj'%(st,w)):
        for k,s in defs(p).items(): D[k][os.path.basename(p)[:8]]=s
    R[w]={(k,tuple(sorted(v.items()))) for k,v in D.items() if len(v)>1 and any(s in(0,1) for s in v.values())}
for k,v in sorted(R['on']): print('GAINED' if (k,v) not in R['oh'] else 'as HEAD',k[:110],v)
print('end',len(R['on']),len(R['oh']))
