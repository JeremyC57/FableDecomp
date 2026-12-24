"""neq_named.py CMPDIR RENFILE PAIRSFILE ROW...: every copy (also unchanged from HEAD) with a name that the kit gives (rename or pair target), bytes differ from the home; used = referenced in the object. From neq_new.py.
neq_new.py CMPDIR RENFILE,.. ROW...: every new or changed code copy of the new object that has a retail home (landed self name or a rename of the kit): bytes vs Fable.exe at the home, relocation fields masked"""
import sys,os,struct
D=sys.argv[1]; ren={}
for f in sys.argv[2].split(','):
    for l in open(f).read().split():
        a,_,n=l.partition('='); ren[a]=n
PR={}
for l in open(sys.argv[3]):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: PR.setdefault(q[2],set()).add(q[3])
rows=sys.argv[4:]; sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
P_,_=C.CP.pairs((os.environ.get('HT') or C.W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent)
home={}
for k,v in P_.items():
    if k.endswith('#self') and v and k[:8] not in ren: home.setdefault(C.N(v),set()).add(k[:8])
for a,n in ren.items(): home.setdefault(C.N(n),set()).add(a)
for n_,t_ in PR.items(): home.setdefault(C.N(n_),set()).update(t_)
GIVE={C.N(n) for n in ren.values()}|{C.N(n) for n in PR}
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
S=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def rd(v,k):
    r=v-0x400000
    for vs,va,rs,rp in S:
        if va<=r<va+max(vs,rs): return x[rp+r-va:rp+r-va+k]
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
tot=bad=noh=0
for a in rows:
    try: H=C.sect('%s/%s.head.obj'%(D,a))
    except FileNotFoundError: H={}
    Q=C.sect('%s/%s.new.obj'%(D,a))
    for k,v in Q.items():
        if not k[1].startswith('.text'): continue
        s=lead(k)
        if s not in GIVE: continue
        us=[str(lead(q))[:50] for q,w in Q.items() if q!=k and not q[1].startswith('.debug') and any(r[2]==s for r in w[4])]; hs=home.get(s)
        if not hs: noh+=1; continue
        b=bytearray(v[3]); tot+=1
        def m(b):
            b=bytearray(b)
            for o_,t,y in v[4]:
                if o_+4<=len(b): b[o_:o_+4]=b'\0\0\0\0'
            return bytes(b)
        if not any(m(rd(int(h,16),len(b)) or b'')==m(b) for h in hs): bad+=1; print('NEQ',a,s[:150],len(b),'home',','.join(sorted(hs)),'sel',v[2],('as HEAD' if k in H and H[k][:4]==v[:4] else 'changed' if k in H else 'new'),'USED by '+us[0] if us else 'unused')
print('checked',tot,'NEQ',bad,'without home',noh)
