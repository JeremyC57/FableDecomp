"""dblk.py PICK OBJDIR : functions that stand strong in more than one file of a kit's groups, at the head and with the kit (a thin row counts as its unit, so the second number is by construction; the link of step 7b proves it)"""
import os,sys,struct,collections; sys.path.insert(0,'w/UN')
def strong(p):
    b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; i=0; S={}; com={}; out=set(); F=[]
    while i<n:
        q=b[ps+18*i:ps+18*i+18]; nm,v,sec,ty,sc,aux=struct.unpack('<8sIhHBB',q); nm=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
        if sc==3 and aux and sec>0 and v==0 and sec not in com:
            com[sec]=b[ps+18*(i+1)+14]
        if sc==2 and sec>0 and ty==0x20: F.append((nm,sec))
        i+=1+aux
    for nm,sec in F:
        ch=struct.unpack_from('<I',b,20+40*(sec-1)+36)[0]
        if not ch&0x1000 or com.get(sec)==1: out.add(nm)      # no COMDAT, or NODUPLICATES
    return out
G=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]

def count(new):
    d=collections.defaultdict(set)
    for g in G:
        for a in [g[0]]+g[1].replace(',',' ').split():
            u=g[0] if new else a; p=sys.argv[2]+'/%s.obj'%a
            for f in strong(p): d[f].add(u)
    return {f:sorted(s) for f,s in d.items() if len(s)>1}
b,a=count(0),count(1); print('strong in more than one unit, among the rows of the groups of the kit: head',len(b),', with the kit',len(a))
for f,s in sorted(b.items()): print('  ',f,*s)
for f,s in sorted(a.items()): print('  STILL',f,*s)
