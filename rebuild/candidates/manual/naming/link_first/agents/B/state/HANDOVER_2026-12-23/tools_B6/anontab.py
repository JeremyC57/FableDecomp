"""anontab.py KDIR (env2, after rb6.sh) : KDIR/out/TABLE_CHANGES.tsv for a kit whose names hold an anonymous namespace. The builder compares names with their ?A0x hash, the table tools without it:
(1) one add line per name up to the hash (apply_table.py refuses a second), none when the table keeps the name; (2) the old names whose table line has another hash get their delete (or rewitness) line."""
import sys,re,json,os
K=sys.argv[1]; O=K+'/out/'; N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
rd=lambda p:[l.split('\t') for l in open(p,encoding='utf-8').read().splitlines()]
T=rd(os.environ['W']+'/rebuild/oracles/reloc_bindings.tsv')[1:]; C=rd(O+'TABLE_CHANGES.tsv'); H,C=C[0],C[1:]; B=json.load(open(O+'_work/base.json')); kid=os.path.basename(O) or 'kit'
R=rd(O+'RENAME.tsv')[1:]; done={}
for x,p,o,note in R:
    if x==p or 'no retail target' in note: continue
    t=o if note.startswith('the self') else re.search(r'0x([0-9A-F]{8})',note).group(1).lower(); done.setdefault((N(x),t),set()).add(o)
gone={(N(q[1]),q[2]) for q in C if q[0]=='delete'}; dl=rw=0
for (x,t),os_ in sorted(done.items()):
    if '?A0x' not in x or (x,t) in gone: continue
    L=[q for q in T if N(q[0])==x and q[1]==t]
    if not L: continue
    bind=set()
    for s in (B[t].get('spellings') or '').split(' || '):
        m=re.match(r'(.*) \(([^()]*)\)$',s)
        if m and N(m[1])==x: bind|={t if b=='self' else b for b in m[2].split(',')}
    rem=sorted(bind-os_)
    if not rem:
        for q in L: C.append(['delete',q[0],t,q[2],'every binder of this spelling (hash aside) is respelt (%s)'%','.join(sorted(os_))]); dl+=1
        gone.add((x,t))
    elif any(q[2] in os_ for q in L): C.append(['rewitness',L[0][0],t,rem[0],'the witness is respelt; %d binders remain'%len(rem)]); rw+=1
have={(N(q[0]),q[1]) for q in T}-gone; seen=set(); D=[]; dr=0
for q in sorted(C,key=lambda q:(q[0]!='delete',q[2],N(q[1]),q[3]!=q[2],q[3])):   # an add's witness: the home itself first
    k=(N(q[1]),q[2])
    if q[0]=='add' and '?A0x' in q[1]:
        if k in seen or k in have: dr+=1; continue
        seen.add(k)
    D.append(q)
open(O+'TABLE_CHANGES.tsv','w',encoding='utf-8').write('\n'.join('\t'.join(q) for q in [H]+D)+'\n'); print('anontab: %d adds dropped, %d deletes and %d rewitness added, %d lines'%(dr,dl,rw,len(D)))
