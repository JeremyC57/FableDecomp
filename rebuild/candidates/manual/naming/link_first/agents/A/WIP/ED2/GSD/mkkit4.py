"""mkkit4.py : inputs of E2_GETDEF_1 from the drafts of view4 (objects: $L/gsd/h at HEAD, $L/gsd/n new, both made by chkv.py)"""
import os,re,sys,glob
sys.path.insert(0,os.environ['KEEP']); sys.argv[1:]=[]
import curetable as C
os.chdir(os.environ['W']); L=os.environ['L']; K='E2_GETDEF_1'; D=L+'/kit_%s/'%K; os.makedirs(D,exist_ok=True)
B={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: B.setdefault((q[0],q[2]),q[1]); B.setdefault((q[0],''),q[1])
ss={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); ss.setdefault(q[0].lower(),q[1])
HOMES={'0057ff92'}; REN={}; hand=[]; rows=[]
for p in sorted(glob.glob(L+'/view4/draft/*.cpp')):
    a=os.path.basename(p)[:8]; t=open(p,errors='replace').read(); f=C.own(a,C.text(C.ent[a])); F0,_=C.read(L+'/gsd/h/%s.obj'%a); F1,_=C.read(L+'/gsd/n/%s.obj'%a)
    if f not in F0: f=re.sub('A0x[0-9a-f]{8}@','A0x0@',f)
    m=re.search(r'^// Leaf: (\S+)',t,re.M); n=f if f in F1 else m[1] if m and m[1] in F1 else next((k for k in F1 if F1[k][2]==1 and k.split('@')[0]==f.split('@')[0]),None)
    if not n: print(a,'no own symbol'); continue
    if n!=f: REN[a]=(f,n)
    x,y=F0[f],F1[n]
    if x[0]!=y[0]: print(a,'BYTES DIFFER')
    for i,j in zip(x[1],y[1]):
        if i[2]!=j[2]:
            t_=B.get((i[2],a)) or B.get((i[2],'')); h=(a,i[2],j[2],t_ or '?')
            if h not in hand: hand.append(h)
    rows.append((a,ss.get(a,n) if '?A0x0@' in n else n))      # an unnamed namespace: HEAD's spelling with its 8 digits, the builder writes it into the Leaf line
for a,(f,n) in REN.items(): hand.append((a,f,n,a)); print('SELF',a,f[:70],'->',n[:90])
for h in hand: print(h[0],h[3],h[1][:60],'->',h[2][:90])
open(D+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in hand))
W={'0057ff92':'RS4 HOME: explicit specialization on local stand-ins -> instance of the shared template (pick-any)'}
with open(D+K+'.tsv','w') as o, open(D+'MODEL.tsv','w') as m:
    o.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); m.write('row\tedit\n')
    for a,n in rows:
        h=a in HOMES; o.write('\t'.join([a,'RS4 HOME' if h else 'RS4 COPY','home' if h else 'copy','home' if h else 'caller','row_edit',n,a,'-'])+'\n')
        m.write(a+'\t'+W.get(a,'names: the retail template instance and its element type' if a in ('00513b60','005794c3','00579786','005ba7f9','00708600') else 'RS4 COPY: GetDef and GetSubDef copies = the retail homes; shared headers')+'\n')
print(len(rows),'rows',len(hand),'hand lines')
