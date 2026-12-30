"""copyhome.py STAGE ROWS.txt OUT [TESTS.tsv] : ANSWERS.md, answer of 29 Dec 19:00 (condition 4 for copies without a home). Run it over the grade 2 rows of a kit, after chk.py, tables.py and testchk.py.
Per row, from HEAD's object and the object of the stage:
 (1) own function = Fable.exe, bytes and every target, at HEAD and now, same relocation places      (3) no flag change (the kit changes none: always true here; name them yourself if it does)
 (4) every new or changed copy WITH a home equals Fable.exe there, bytes and every target that has a name
 (4b) copies WITHOUT a home: is one of them reached from the own function (also through another copy)?   (5) TESTS.tsv of testchk.py says PASS
Per copy without a home: its bytes in Fable.exe at function starts (relocated fields masked, from 8 bytes on; calls to named functions must agree) and the same name in the objects of HEAD that are at hand (sum_head.pkl).
Writes OUT/COPY_ROWS.tsv, OUT/COPY_NOHOME.tsv, OUT/MODEL_TESTS.tsv (only rows where all holds) and prints what does not hold. Compiles at most the rows given."""
import sys
from grade import *
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]
nm,vs,va,rs,rp=next(q for q in (struct.unpack_from('<8sIIII',X,so+40*i) for i in range(struct.unpack_from('<H',X,pe+6)[0])) if q[0].startswith(b'.text')); TV=va+0x400000; TX=X[rp:rp+rs]
START={int(k[:8],16) for k in P if k.endswith('#self')}|{int(z[1],16) for k,v in P.items() if not k.endswith('#self') for z in v}
for i in range(len(TX)-5):
    if TX[i]==0xe8:
        t=TV+i+5+struct.unpack_from('<i',TX,i+1)[0]
        if TV<=t<TV+rs and t%16==0: START.add(t)
def hom(s): return HOME.get(nn(s)) or HOME.get(ge(nn(s))) or set()
_f={}
def search(f):
    x,rel=f; k=(x,tuple(rel))
    if k in _f: return _f[k]
    m=set(i for o,t,s in rel for i in range(o,o+4))
    if len(x)<8: _f[k]=('too short',[]); return _f[k]
    rx=re.compile(b''.join(b'.' if i in m else re.escape(x[i:i+1]) for i in range(len(x))),re.S); out=[]; p=0
    while 1:
        z=rx.search(TX,p)
        if not z: break
        p=z.start()+1; a=TV+z.start()
        if a not in START and not(TX[z.start()-1:z.start()] in(b'\xcc',b'\x90')): continue
        ok=True
        for o,t,s in rel:
            h=hom(s)
            if t==0x14 and h:
                v=(a+o+4+struct.unpack_from('<i',TX,z.start()+o)[0]-struct.unpack_from('<i',x,o)[0])&0xffffffff
                if '%08x'%v not in h: ok=False
        if ok: out.append('%08x'%a)
    fixed=len(x)-len(m); _f[k]=(('found' if out else 'not found')+(' (few fixed bytes: %d)'%fixed if fixed<8 else ''),out); return _f[k]
def fns(sm): return {x[0]:(s[1],tuple(z for z in s[2])) for s in sm['secs'] or () if s[0].startswith('.text') for x in s[3] if x[0][:1] not in '$_' or x[0][:3]=='_$E'}
def main(st,rows,out,tests):
    H=head(rows); N=new(st,rows); WT={x:d['right'] for x,d in D.items()}; KIT=os.path.basename(os.path.abspath(st)); KA={l.split('\t')[0]:l.rstrip('\n').split('\t')[9] for l in open(HERE+'ADDR.tsv') if l.count('\t')>8}; R=evaluate(rows,H,N,WT); T={}
    if tests: T={l.split('\t')[0]:l.split('\t')[1] for l in open(tests) if '\t' in l}
    U=collections.defaultdict(lambda:collections.defaultdict(set))
    for a,s in pickle.load(open(HERE+'sum_head.pkl','rb')).items():
        s=s[-1] if isinstance(s,tuple) else s
        if isinstance(s,dict) and s.get('secs'):
            for k,v in fns(s).items(): U[k][v].add(a)
    RO=[];CO=[];MO=[]
    for a in rows:
        me=R[a]['self']; b,nh=copies(a,H[a],N[a],me); A,B=fns(H[a]),fns(N[a]); why=[]
        hs=selfname(a,H[a],[P.get(a+'#self','')]) or ''; f1,f2=func(H[a],hs),func(N[a],me)
        if not f1 or not retail(a,f1)[0]: why.append('1: own function at HEAD')
        if not f2 or not retail(a,f2)[0] or R[a]['own']!='equal' or [z for z in R[a]['left'] if KA.get(z[0] if isinstance(z,tuple) else z)==KIT]: why.append('1: own function now')
        if f1 and f2 and [q[:2] for q in f1[1]]!=[q[:2] for q in f2[1]]: why.append('1: relocation places')
        if b: why.append('4: '+' '.join(b))
        ch=[s for s in B if s!=me and not(s in A and A[s]==B[s])]; homed=0
        for s in ch:
            h=hom(s)
            if not h: continue
            homed+=1; best=None
            for x in h:
                e,refs=retail(x,func(N[a],s)); w=[(q,t) for o,q,t in refs if hom(q) and t not in hom(q)]
                if e and (best is None or len(w)<len(best)): best=w
            if best is None: why.append('4: bytes of '+s)
            for q,t in best or (): why.append('4: copy %s: %s goes to %s in Fable.exe'%(s[:80],q[:80],t))
        reach=set(); todo=[me]; defs={x[0]:s for s in N[a]['secs'] for x in s[3] if x[0][:1]!='$'}      # what is reached from the own function inside this object (a copy with a home is Fable.exe's own function there: stop)
        while todo:
            s=todo.pop()
            if s!=me and hom(s): continue
            for z in (func(N[a],s) or (b'',()))[1]:
                if z[2] in B and z[2] not in reach: reach.add(z[2]); todo.append(z[2])
        rn=[s for s in nh if s in reach]
        if rn: why.append('4b: reached from the own function: '+' '.join(rn))
        c=collections.Counter()
        for s in nh:
            v=B[s]; w,at=search(func(N[a],s)); c[w.split(' (')[0]]+=1; V=U.get(s,{}); same=len(V.get(v,())); oth=sorted(((len(r),k) for k,r in V.items() if k!=v),key=lambda q:-q[0]); note=''
            if oth:
                fo=[]
                for n_,k in oth:
                    r=sorted(V[k])[0]; w2,at2=search((k[0],k[1])); fo.append('%d object(s), e.g. %s: %s %s'%(n_,r,w2,' '.join(at2[:3])))
                note='other bytes at HEAD: '+' | '.join(fo)+(' ; HEAD\'s object of this row has it with other bytes' if s in A and A[s]!=v else '')
            CO.append((a,s,len(v[0]),w,' '.join(at[:4])+(' and %d more'%(len(at)-4) if len(at)>4 else '') or '-',same,sum(q[0] for q in oth),note or '-'))
        t=T.get(a,'not run')
        if not t.startswith('PASS'): why.append('5: '+t)
        RO.append((a,'holds' if not why else 'OPEN',homed,len(nh),c['found'],c['not found'],c['too short'],t,' || '.join(why) or '-'))
        if not why: MO.append((a,'',"own function unchanged, classes replaced; %d copies without a home, none called by the row"%len(nh)))
    os.makedirs(out,exist_ok=True); w=lambda n,h,L: open(out+'/'+n,'w').write(''.join('\t'.join(map(str,x))+'\n' for x in [h]+L))
    w('COPY_ROWS.tsv','address conditions copies_with_home copies_without_home found not_found too_short test reason'.split(),RO)
    w('COPY_NOHOME.tsv','address symbol length in_Fable.exe at same_bytes_in_objects_at_HEAD other_bytes_in_objects_at_HEAD note'.split(),CO)
    w('MODEL_TESTS_2.tsv',('address','test','why'),MO)
    print('COPYHOME rows',len(rows),'hold',len(MO),'copies without a home',len(CO),dict(collections.Counter(x[3].split(' (')[0] for x in CO)),'with other bytes at HEAD',sum(1 for x in CO if x[6]))
    for x in RO:
        if x[1]=='OPEN': print('  OPEN',x[0],x[-1][:300])
if __name__=='__main__': main(sys.argv[1].rstrip('/'),open(sys.argv[2]).read().split(),sys.argv[3],sys.argv[4] if len(sys.argv)>4 else None)
