"""own.py HEADDIR NEWDIR ROW... [name=address ...] : own function against HEAD's object (code bytes, offsets, types, data targets), and against Fable.exe: every relative and data reference read at the retail address;
the landed name of the target must be the reference's name (name=address adds names this kit gives). Then every other function the new object defines whose name is landed: bytes against Fable.exe with the references masked."""
import sys,os
sys.path.insert(0,os.environ['KEEP']);import prove2 as P
N=P.N;args=[a for a in sys.argv[3:] if '=' not in a];ex=dict((a[a.rindex('=')+1:],a[:a.rindex('=')]) for a in sys.argv[3:] if '=' in a);S_=P.selfs([]);S_.update(ex);AT={}
for k,v in S_.items(): AT.setdefault(N(v),[]).append(int(k,16))
def fn(o,want):
    s,y=P.DC.read(o);r={}
    for z in y.values():
        if z['sec']>0 and z['cls']==2 and s[z['sec']-1]['name'].startswith('.text'): r[N(z['name'])]=(s[z['sec']-1],y,z)
    return r
def mask(c,L=None):
    b=bytearray(c['raw'][:L])
    for o,i,t in c['rel']:
        if o+4<=len(b): b[o:o+4]=b'\0'*4
    return bytes(b)
import subprocess
hs=P.selfs(args);ok=0
for a in args:
    h=fn(sys.argv[1]+'/'+a+'.obj',0);n=fn(sys.argv[2]+'/'+a+'.obj',0);old=N(hs[a]);new=N(ex.get(a,hs[a]));bad=[]
    if old not in h or new not in n: print(a,'own function missing',old[:60],new[:60]);continue
    c,y,z=h[old];d,w,q=n[new]
    if mask(c)!=mask(d): bad.append('bytes differ %d %d'%(len(c['raw']),len(d['raw'])))
    if [(o,t) for o,i,t in c['rel']]!=[(o,t) for o,i,t in d['rel']]: bad.append('relocations differ')
    chg=[]
    for (o,i,t),(o2,i2,t2) in zip(c['rel'],d['rel']):
        x,x2=N(y[i]['name']),N(w[i2]['name'])
        if x!=x2: chg.append((x,x2))
        if t2==0x14:
            v=P.val(int(a,16)+o2,t2);k=S_.get('%08x'%v)
            if k and N(k)!=x2: bad.append('+%x %s, landed name of %08x is %s'%(o2,x2[:70],v,k[:70]))
    r=bytearray(P.rd(int(a,16),len(d['raw'])));m=mask(d)
    for o,i,t in d['rel']: r[o:o+4]=b'\0'*4
    if bytes(r).rstrip(b'\xcc')!=m.rstrip(b'\xcc\x90'): bad.append('not retail bytes')
    cp=[]
    for nm,(d,w,q) in sorted(n.items()):
        if nm==new: continue
        hm=AT.get(nm)
        if not hm:
            cp.append('? '+nm[:60]);continue
        e=[]
        for v in hm:
            r=bytearray(P.rd(v,len(d['raw'])));
            for o,i,t in d['rel']: r[o:o+4]=b'\0'*4
            e.append(bytes(r)==mask(d) and all(t!=0x14 or not S_.get('%08x'%P.val(v+o,t)) or N(S_['%08x'%P.val(v+o,t)])==N(w[i]['name']) for o,i,t in d['rel']))
        cp.append(('= ' if any(e) else '# ')+nm[:70]+' %08x'%hm[0]+('' if any(e) else ' copy %d'%len(d['raw'])))
    ok+=not bad;print(a,'OK' if not bad else 'BAD '+' ; '.join(bad),'| names',[k[0][:50]+' -> '+k[1][:60] for k in dict.fromkeys(chg)],'\n     '+'\n     '.join(k for k in cp if k[0]!='=')+' (equal copies: %d)'%sum(k[0]=='=' for k in cp))
print(ok,'of',len(args),'OK')
