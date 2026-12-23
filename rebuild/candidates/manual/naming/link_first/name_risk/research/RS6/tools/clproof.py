"""clproof.py <list>: compiles edited rows with the lane's cl and compares every function of the object with the snapshot object, names mapped
 list lines: address TAB file with the new text TAB json {old: new}.   prints per row OK / DIFF and what differs"""
import sys,os,json,struct,re,subprocess
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *
sys.dont_write_bytecode=True
nh=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def funcs(p):
    """{symbol: (bytes with relocated fields zeroed, [(offset, type, name)], selection)} of the code sections; undefined names; data symbols"""
    b=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',b,0); strt=symp+18*nsym
    def nm(raw):
        if raw[:4]==b'\0\0\0\0':
            o=struct.unpack_from('<I',raw,4)[0]; return b[strt+o:b.index(b'\0',strt+o)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    secs=[struct.unpack_from('<8sIIIIIIHHI',b,20+opt+40*i) for i in range(nsec)]; syms=[None]*nsym; i=0; sel={}
    while i<nsym:
        q=symp+18*i; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',b,q+8); syms[i]=(nm(b[q:q+8]),v,sc,ty,cl)
        if cl==3 and na and v==0 and sc>0 and syms[i][0]==secs[sc-1][0].rstrip(b'\0').decode('latin1'): sel[sc]=b[q+18+14]
        i+=1+na
    out={}; und=set()
    for s in syms:
        if s and s[2]==0 and s[4]==2: und.add(nh(s[0]))
    for k,sc in enumerate(secs,1):
        if not sc[9]&0x20: continue
        d=bytearray(b[sc[4]:sc[4]+sc[3]]); rel=[]
        own=sorted((s[1],s[4]!=2,s[0]) for s in syms if s and s[2]==k and s[4] in(2,3) and not s[0].startswith(('.','$')))
        for r in range(sc[7]):
            va,si,ty=struct.unpack_from('<IIH',b,sc[5]+10*r); t=syms[si]; n=t[0]
            if t[4] in(3,6) and (n.startswith(('$','.'))): n='local'
            rel.append((va,ty,nh(n)+('+%x'%struct.unpack_from('<I',d,va)[0] if ty==6 and n!='local' else ''))); d[va:va+4]=b'\0'*4
        for v,st,n in own: out[nh(n)]=(bytes(d[own[0][0]:]) if v==own[0][0] else b'',tuple(rel),sel.get(k,0))
    return out,und
def data(p):
    """{symbol: (bytes with relocated fields zeroed, [(offset, name)])} of the class tables and the other named data"""
    b=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',b,0); strt=symp+18*nsym
    def nm(raw):
        if raw[:4]==b'\0\0\0\0':
            o=struct.unpack_from('<I',raw,4)[0]; return b[strt+o:b.index(b'\0',strt+o)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    syms=[None]*nsym; i=0
    while i<nsym:
        q=symp+18*i; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',b,q+8); syms[i]=(nm(b[q:q+8]),v,sc,cl); i+=1+na
    out={}
    for k in range(1,nsec+1):
        s=struct.unpack_from('<8sIIIIIIHHI',b,20+opt+40*(k-1)); own=sorted((y[1],y[0]) for y in syms if y and y[2]==k and y[3]==2)
        if s[9]&0x20 or s[0].startswith((b'.debug',b'.drectve')) or not own or s[9]&0x80: continue
        d=bytearray(b[s[4]:s[4]+s[3]]); rel=[]
        for r in range(s[7]):
            va,si,ty=struct.unpack_from('<IIH',b,s[5]+10*r); rel.append((va,nh(syms[si][0]) if syms[si][3]==2 else 'local')); d[va:va+4]=b'\0'*4
        for j,(v,n) in enumerate(own):
            e=own[j+1][0] if j+1<len(own) else len(d); out[nh(n)]=(bytes(d[v:e]),[(o-v,q) for o,q in sorted(rel) if v<=o<e])
    return out
def compare_data(a,b,mp):
    """class tables and named data of the new object against the old one, names mapped; a table that is new or gone is told as well"""
    A,B=data(a),data(b); mp={nh(k):nh(v) for k,v in mp.items()}; bad=[]; m=lambda n:mp.get(n,n)
    for k,(d,r) in A.items():
        if m(k) not in B: bad.append('gone:'+k); continue
        d2,r2=B[m(k)]
        if d!=d2 or [(o,m(n)) for o,n in r]!=r2: bad.append('TABLE:%s %s'%(k,('length %d, was %d'%(len(d2)//4,len(d)//4) if len(d)!=len(d2) else [(o//4,m(x),y) for (o,x),(_,y) in zip(r,r2) if m(x)!=y][:2])))
    return bad+['NEWTABLE:'+k for k in B if k.startswith('??_7') and k not in {m(q) for q in A}]
def compare(a,b,mp):
    fa,ua=funcs(a); fb,ub=funcs(b); mp={nh(k):nh(v) for k,v in mp.items()}; bad=[]
    m=lambda n:mp.get(n,n) if '+' not in n else mp.get(n.rsplit('+',1)[0],n.rsplit('+',1)[0])+'+'+n.rsplit('+',1)[1]
    for k,(d,r,s) in fa.items():
        k2=m(k)
        if k2 not in fb: bad.append('gone:'+k); continue
        d2,r2,s2=fb[k2]
        if d!=d2: bad.append('BYTES:'+k)
        elif [(o,t,m(n)) for o,t,n in r]!=[tuple(q) for q in r2]: bad.append('RELOC:%s %s'%(k,[ (m(x[2]),y[2]) for x,y in zip(r,r2) if m(x[2])!=y[2]][:2]))
        if s!=s2: bad.append('SELECTION:'+k)
    bad+=['new:'+k for k in fb if k not in {m(q) for q in fa}]
    return bad,sorted(ub-{m(x) for x in ua}),sorted({m(x) for x in ua}-ub)
if __name__=='__main__':
    LST=open(sys.argv[1]).readlines()
    os.environ['FABLE_ROOT']=W; os.environ['WINEPREFIX']=S+'/wine/prefix2'; os.environ['LANDVERIFY_WORK']=ME+'/work/lv'; os.chdir(W)
    sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
    rows={r[0]:r for r in tsv(LK+'/lp4/rows.tsv')}; D=ME+'/work/cl'; os.makedirs(D,exist_ok=True)
    slf=dict((r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False))
    for l in LST:
        a,f,mp=l.rstrip('\n').split('\t')[:3]; mp=json.loads(mp); s=D+'/%s.cpp'%a; open(s,'w',encoding='utf-8').write(V.vc71(open(f,encoding='utf-8').read())); o=D+'/%s.obj'%a
        if os.path.exists(o): os.unlink(o)
        V.use_toolset(rows[a][2]); r=V.cl(['/nologo','/c']+rows[a][3].split()+['/Fo'+V.wpath(o),V.wpath(s)],V.env())
        if not os.path.exists(o): print(a,'NO OBJECT',[x for x in r.stdout.splitlines() if 'error' in x][:2]); continue
        bad,new,gone=compare(LK+'/lp4/obj/%s.obj'%a,o,mp); me=[x for x in bad if nh(slf.get(a,'?')) in x and not x.startswith('new')]
        print(a,'OWN FUNCTION DIFFERS' if me else 'OK' if not [x for x in bad if x[:5] in('BYTES','RELOC')] and not new else 'OTHER',bad[:5],'new names',new[:3],'gone',gone[:3])
