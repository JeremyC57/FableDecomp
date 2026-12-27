"""rk1.py CMPDIR KITDIR RDIR : for every row of KITDIR/all.txt: own function by bytes in the new object, new name, pairs (owner old new retail-target), new/gone/changed symbols"""
import sys,os,re,struct,csv,concurrent.futures as cf
D,KD,RD=sys.argv[1:4]; sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
rows=open(KD+'/all.txt').read().split(); csv.field_size_limit(10**8)
NN={}
for p in ('PLAN.tsv','PLAN_2.tsv','EXTRA_ROWS.tsv','ALL.tsv'):
    if not os.path.exists(RD+'/'+p): continue
    r=list(csv.reader(open(RD+'/'+p),delimiter='\t',quoting=csv.QUOTE_NONE)); h=r[0]
    i=[k for k,x in enumerate(h) if x.startswith('new_name')]
    if not i: continue
    for q in r[1:]: NN.setdefault(q[0],set()).update(q[i[0]].split())
if os.path.exists(KD+'/HAND0.tsv'):   # names chosen by hand for this kit win (2026-12-25: two functions with the same bytes in one object)
    import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
    for _a,(_o,_n) in hand0.own(KD).items(): NN[_a]={_n}
P_,_=C.CP.pairs(os.environ['HT'],os.environ['CENSUS_CACHE'],addrs=set(rows),ent=C.ent)
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
S=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def rd(v,k):
    r=v-0x400000
    for vs,va,rs,rp in S:
        if va<=r<va+max(vs,rs): return x[rp+r-va:rp+r-va+k]
def raw(p):   # name -> long mangled name as in the object
    s,y=C.DC.read(p); return {C.N(q['name']):q['name'] for q in y if isinstance(q,dict)}
with cf.ThreadPoolExecutor(2) as ex: objs={a:ex.submit(lambda a=a:(C.cc(a,'head'),C.cc(a,'new'))) for a in rows}
ren=open(KD+'/ren.txt','w'); prs=open(KD+'/pairs.tsv','w'); dat=open(KD+'/data.tsv','w'); seen=set(); bad=[]
for a in rows:
    h,w=objs[a].result()
    if not h or not w: print(a,'COMPILE'); bad.append(a); continue
    H,Q=C.sect(h),C.sect(w); old=P_.get(a+'#self'); R=raw(w)
    f=lambda D,s:[v for k,v in D.items() if k[1].startswith('.text') and lead(k)==C.N(s or '')]
    o=f(H,old)
    if not o: print(a,'NO HEAD SELF',old); bad.append(a); continue
    o=o[0]; m=lambda v:(v[0],v[3],[r[0] for r in v[4]])
    c=[(lead(k),v) for k,v in Q.items() if k[1].startswith('.text') and m(v)==m(o)]
    pl={C.N(q) for q in NN.get(a,())}
    pick=[q for q in c if q[0]==C.N(old)] if not (pl-{C.N(old)}) else []
    pick=pick or [q for q in c if q[0] in pl] or [q for q in c if q[0]==C.N(old)] or (c if len(c)==1 else [])
    if len(pick)!=1: print(a,'NO NEW SELF','old',old,'candidates',[q[0] for q in c],'plan',sorted(pl)); bad.append(a); continue
    nn,w_=pick[0]; full=R.get(nn,nn)
    print(a,'SAME',o[0],'NAME '+(full if nn!=C.N(old) else '=' )+('' if nn==C.N(old) or nn in pl else ' NOT IN PLAN'))
    hn=[q for q in NN.get(a,()) if C.N(q)==nn and re.search(r'\?A0x[0-9a-f]{8}@',q)]   # own names keep the ?A0x hash of the PDB (EXTRA_RULES 449-458; main 2026-12-25); pairs.tsv stays without it
    if nn!=C.N(old) or (hn and hn[0]!=old): ren.write('%s=%s\n'%(a,hn[0] if hn else full))
    HR=raw(h)
    for p,q in zip(o[4],w_[4]):
        if p[2]==q[2]: continue
        r=rd(int(a,16)+p[0],4)
        if r is None: continue
        t=struct.unpack('<i',r)[0]; t=int(a,16)+p[0]+4+t if p[1]==0x14 else t&0xffffffff
        l='\t'.join((a,HR.get(p[2],p[2]),R.get(q[2],q[2]),'%08x'%t))
        if l in seen: continue
        seen.add(l); prs.write(l+'\n')   # class tables too: without the line respell cannot prove a row whose table takes another name (C_MODETAB_1, C_LODINFO_1, 2026-12-24)
    for k in Q:
        if k not in H and k[1]!='.debug$S' and lead(k)!=nn: print('    NEW',k[1],lead(k),Q[k][0],'sel',Q[k][2])
    for k in H:
        if k not in Q and k[1]!='.debug$S' and lead(k)!=C.N(old): print('    GONE',k[1],lead(k),H[k][0])
    for k in H:
        if k in Q and k[1].startswith('.text') and H[k]!=Q[k] and lead(k)!=nn: print('    CHG',lead(k),H[k][0],'->',Q[k][0],'' if H[k][3]!=Q[k][3] else '(names only)')
for q in (ren,prs,dat): q.close()
print('rows',len(rows),'bad',len(bad),*bad)
