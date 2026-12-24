"""rs3_try.py [LIST] : RS3's F_ hunks on HEAD's text of every free row, compiled in memory (nothing in the tree is touched): own function, class table slots changed, landed copies better/worse/gone, new undefined names without
a landed home. -> $L/rs3/TRY.tsv, texts $L/rs3/text/ROW.cpp"""
import os,sys,re,subprocess
sys.path.insert(0,os.environ['KEEP']); A_=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C, tdecl as TD, rs3_apply as RA
L=os.environ['L']+'/rs3'; os.makedirs(L+'/text',exist_ok=True); os.makedirs(L+'/t',exist_ok=True)
R=[]
for a,h in sorted(RA.H.items()):
    g=[x for x in h if x[0].startswith('F_')]
    if re.match(r'[0-9a-f]{8}$',a) and g: R.append((g[0][0],a,g))
if A_: R=[r for r in R if r[1] in A_]
hold={}
for i in range(0,len(R),200):
    for l in subprocess.run(['python3',os.environ['KEEP']+'/holder.py']+[r[1] for r in R[i:i+200]],capture_output=True,text=True).stdout.split('\n'):
        q=l.split()
        if len(q)>1 and re.match(r'[0-9a-f]{8}$',q[0]): hold[q[0]]=q[1]
R.sort(key=lambda r:('_copy' in r[0],r[0],r[1])); out=L+'/TRY.tsv'; have=set()
if os.path.exists(out): have={l.split('\t')[0] for l in open(out)}
else: open(out,'w').write('row\tgroup\tholder\tresult\town\ttable_slots_changed\ttables\tbetter\tworse\tgone\tnew_undefined\tworse_names\n')
for g,a,h in R:
    if a in have and not A_: continue
    def w(*q): 
        l='\t'.join([a,g[:-5],hold.get(a,'?')]+[str(x) for x in q])
        print(l[:300]) if A_ else open(out,'a').write(l+'\n')
    if hold.get(a) not in('free','A:ED2') and not A_: w('not free'); continue
    kv=C.ent.get(a)
    if not kv: w('no catalog line'); continue
    s=C.text(kv); t=s
    for nm,p,x in h:
        open(L+'/t/c','w',errors='surrogateescape').write(t)
        r=subprocess.run(['patch','-s','-F0','-o',L+'/t/r','-r',L+'/t/rej',L+'/t/c'],input=x.replace('\r\n','\n').encode(),capture_output=True)
        if r.returncode: t=None; break
        t=open(L+'/t/r',errors='surrogateescape').read()
    if t is None: w('hunk does not fit'); continue
    if t==s: w('already in'); continue
    o,n=L+'/t/h.obj',L+'/t/n.obj'
    if C.comptext(s,o,kv) is not True: w('HEAD does not compile'); continue
    os.environ['TC_TIMEOUT']='25'; ok=C.comptext(t,n,kv); os.environ['TC_TIMEOUT']='45'
    if ok is not True: w('does not compile: '+str(ok)[-200:].replace('\n',' ').replace('\t',' ')); continue
    F0,V0=C.read(o); F1,V1=C.read(n); f=C.own(a,s) or ''; f=f if f in F0 else re.sub('A0x[0-9a-f]{8}@','A0x0@',f); own=f in F0 and f in F1 and F0[f][:2]==F1[f][:2]
    R0=C.rate(o,F0); R1=C.rate(n,F1); nu=[x for x in TD.undef(n)-TD.undef(o) if x not in C.SB.AT]; sl=0
    for v in V1:
        x={r[0]:r[2] for r in V0.get(v,((),()))[1]} if v in V0 else {}; sl+=sum(x.get(r[0])!=r[2] for r in V1[v][1])
    wo=[x for x in R0 if R0[x] and not R1.get(x,True)]+[x for x in R1 if x not in R0 and not R1[x]]; be=[x for x in R1 if R1[x] and not R0.get(x,False)]; go=[x for x in R0 if x not in R1]
    open(L+'/text/%s.cpp'%a,'w',errors='surrogateescape').write(t)
    w('ok' if own and not wo and not nu else 'look','same' if own else 'CHANGED',sl,len(V1),len(be),len(wo),len(go),' '.join(nu)[:300],' '.join(wo)[:300])
if not A_: open(L+'/END','w').write('end\n')
