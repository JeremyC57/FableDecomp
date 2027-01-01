"""tabdel.py KIT : after the build: the delete lines of $L/kit_KIT/TABDEL.tsv (symbol, address, witness, reason) go into TABLE_CHANGES.tsv (an old line of the builder for the same pair stays alone), and RESIDUAL_OK.tsv gets a line for every spelling
that the text search of gate step 3b hits outside the kit. Proof: every landed row whose text is hit is compiled at the head (L/w/td/KIT) and must neither define nor refer to the spelling; tests hit are only listed. Repeatable."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
K=sys.argv[1]; kd=S+'/codex_review/kits/%s/'%K; T=[l.rstrip('\n').split('\t') for l in open(L7+'kit_%s/TABDEL.tsv'%K)]
mine={l.split('\t')[0] for l in open(kd+'FILES.tsv').read().splitlines()[1:]}; kr=set(open(kd+'rows.txt').read().split())
def booked(s,o):
    """the booked address when the object only holds an unused copy of s whose bytes (relocated fields masked) and call targets are those of the address that the kit's extra/NOHOME_BOOK.tsv books for s"""
    nb={q[0]:q[1] for q in (l.split('\t') for l in open(L7+'kit_%s/extra/NOHOME_BOOK.tsv'%K).read().splitlines()[1:]) if q[1].startswith('addr:')} if os.path.exists(L7+'kit_%s/extra/NOHOME_BOOK.tsv'%K) else {}
    if s not in nb: return None
    X=nb[s][5:]; g={}; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re\nT=')],g); F=g['funcs'](o)
    if s not in F or any(r==s for k,v in F.items() for _,r in v[2]): return None
    E=open(os.environ.get('FABLE_EXE') or S+'/Fable.exe','rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
    sel,b,R=F[s]; v=int(X,16)-0x400000; m=next(E[rp+v-va:rp+v-va+len(b)] for va,rs,rp in(struct.unpack_from('<III',E,pe+24+op+40*i+12) for i in range(ns)) if va<=v<va+rs); k={i for o_,_ in R for i in range(o_,o_+4)}
    if sel==1 or any(i not in k and b[i]!=m[i] for i in range(len(b))): return None
    T=collections.defaultdict(set)
    for f,i,j in(('self_symbols',1,0),('reloc_bindings',0,1)):
        for l in open(W+'rebuild/oracles/%s.tsv'%f,encoding='latin1'):
            q=l.rstrip('\n').split('\t'); len(q)>1 and T[q[i]].add(q[j].lower().replace('0x',''))
    return X if all('%08x'%((int(X,16)+o_+4+struct.unpack_from('<i',m,o_)[0])&0xffffffff) in T[r] for o_,r in R) else None
def pat(old):
    dm=subprocess.run(['llvm-undname',old],capture_output=True,text=True).stdout.strip().splitlines()[-1]; m=re.search(r'(\w+)::(~?\w+)\(',dm) or re.search(r'(\w+)::(\w+)$',dm)
    return (r'\b%s::%s\b'%m.groups(),'%s::%s'%m.groups()) if m else (re.escape(old),old)
p=kd+'TABLE_CHANGES.tsv'; t=open(p,encoding='latin1').read(); have={tuple(l.split('\t')[1:3]) for l in t.splitlines()[1:]}; A=[x for x in T if(x[0],x[1]) not in have]
ok=True; BK={}; R=[]; od=L7+'w/td/'+K; stop=[]
for s,a,w,n in T:
    q,x=pat(s); h=[f for f in subprocess.run(['grep','-rlE',q,'rebuild/src/compiled','rebuild/tests'],cwd=W,capture_output=True,text=True).stdout.split() if f not in mine]; src=sorted({f[-12:-4] for f in h if '/tests/' not in f}-kr); tst=[f for f in h if '/tests/' in f]
    if not h: print(a,x[:60],'no hit outside the kit'); continue
    comp(None,[b for b in src if not os.path.exists(od+'/%s.obj'%b)],od); hold=[]; miss=[b for b in src if not os.path.exists(od+'/%s.obj'%b)]
    for b in src:
        if b not in miss and any(ah(y[0])==ah(s) for y in syms(od+'/%s.obj'%b)): hold.append(b)
    bk=[(b,booked(s,od+'/%s.obj'%b)) for b in hold]; bk=[y for y in bk if y[1]]; hold=[b for b in hold if b not in dict(bk)]
    print(a,x[:60],'| booked copies',bk,'| rows',len(src),'tests',len(tst),'no object',miss,'HOLD',hold); ok&=not miss and not hold
    R.append('%s\t%s: the text search looks for `%s`; rows hit outside the kit: %s; test files hit: %d, not read (0x%s)\n'%(s,K,x,('%d (%s), each compiled from the head of this kit, %s'%(len(src),' '.join(src[:12])+(' ..' if len(src)>12 else ''),('none refers to this spelling; %s hold an unused copy of it, equal in bytes and call target to 0x%s, which NOHOME_BOOK.tsv books'%(' '.join(y[0] for y in bk),bk[0][1].upper()) if bk else 'none defines or refers to this spelling'))) if src else 'none',len(tst),a.upper()))
if not ok: sys.exit('NOT PROVEN, nothing written')
open(p,'a',encoding='latin1').write(('' if t.endswith('\n') else '\n')+''.join('delete\t%s\t%s\t%s\t%s: %s\n'%(s,a,w,K,n) for s,a,w,n in A))
p=kd+'RESIDUAL_OK.tsv'; t=open(p,encoding='latin1').read() if os.path.exists(p) else 'symbol\treason\n'; hv={l.split('\t')[0] for l in t.splitlines()}; open(p,'w',encoding='latin1').write(t.rstrip('\n')+'\n'+''.join(r for r in R if r.split('\t')[0] not in hv)); print('delete lines added',len(A),'residual lines',len(R))
