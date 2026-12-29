# sim.py KIT: puts a kit's inputs into the own tree ahead/t, lets respell_batch.assemble() write the tables from them (no compile: every row counts as proven, no object is read
# there), makes the kit folder and leaves the tree at HEAD again. Trial objects are read only to compare HAND.tsv with the names that really change.
import sys,os,re,pickle,types,shutil,subprocess,hashlib,collections,json,argparse,struct
sys.dont_write_bytecode=True; S='@S@/'; A=S+'lanes/ahead/'; T=A+'t'; K=sys.argv[1]
k,L,f=next(l.split() for l in open(A+'kits.txt') if l.split()[0]==K); I=S+f'lanes/{L}/in/{K}/'; os.chdir(T); os.environ.update(FABLE_ROOT=T,W=T,S=S[:-1])
if os.path.isdir(A+'fixin/'+K):
    M=A+'in/'+K+'/'; shutil.rmtree(M,ignore_errors=True); shutil.copytree(I,M); [shutil.copy(os.path.join(d,x),M+os.path.relpath(os.path.join(d,x),A+'fixin/'+K)) for d,_,fs in os.walk(A+'fixin/'+K) for x in fs]; I=M; print('WITH MY TRIAL INPUT',sorted(x for _,_,fs in os.walk(A+'fixin/'+K) for x in fs))
sh=lambda *c:subprocess.run(c,capture_output=True,text=True); sh('git','checkout','-q','--','.'); sh('git','clean','-fdq','rebuild/src','rebuild/tests','rebuild/include','rebuild/oracles','rebuild/manifest','ghidra_out')
sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); sys.argv=['x']; import respell_batch as RB; CP=RB.CP; ent=CP.catalog(T); P_,miss=pickle.load(open(A+'P.pkl','rb')); B=CP.binders(P_)
rd=lambda n:[l.split('\t') for l in open(I+n,encoding='utf-8').read().split('\n')[1:] if l.strip()] if os.path.exists(I+n) else []
rows=[r for r in open(I+'rows.txt').read().split()]; xr={f[:8] for d in('src','tests') for f in os.listdir(I+d)}|{q[0].lower() for q in rd('HAND.tsv')}; xr-=set(rows); xr and print('ROWS BESIDE rows.txt (texts or changed names)',len(xr)); rows+=sorted(xr); say=lambda *a:print(*a)
m2=[r for r in rows if r in miss]; m2 and say('NO CENSUS ENTRY',m2)
hp={}
for n in ('HDRPATH','HDRPATH.tsv'):
    if os.path.exists(I+n):
        for l in open(I+n):
            q=l.rstrip('\n').split('\t'); hp[q[0]]=q[1] if q[1].startswith('rebuild/') else 'rebuild/include/'+q[1]
new=open(I+'NEW').read().split() if os.path.exists(I+'NEW') else []; hdrs=[]; add=[]
for h in sorted(os.listdir(I+'hdr')) if os.path.isdir(I+'hdr') else []:
    q=next((x for x in new if x.endswith('/'+h)),None) or hp.get(h) or 'rebuild/include/engine/'+h; b=open(I+'hdr/'+h,'rb').read().replace(b'\r\n',b'\n')
    if q in new:
        if os.path.exists(q): say('NEW HEADER STANDS AT HEAD',q)
        os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(b); add.append(q); continue
    if not os.path.exists(q): say('HEADER PATH UNKNOWN',h,q); continue
    o=open(q,'rb').read(); b=b.replace(b'\n',b'\r\n') if b'\r\n' in o else b
    if b==o: say('HEADER EQUAL TO HEAD (aphdr.py stops)',q); continue
    open(q,'wb').write(b); hdrs.append(q)
src=[]
for d,fl in (('src','Source'),('tests','TestSource')):
    for x in sorted(os.listdir(I+d)):
        a=x[:8]; q='rebuild/'+('src/compiled/' if d=='src' else 'tests/')+ent[a][fl]; o=open(q,'rb').read(); b=open(I+d+'/'+x,'rb').read().replace(b'\r\n',b'\n'); b=b.replace(b'\n',b'\r\n') if b'\r\n' in o else b
        if a not in rows: say('FILE OF NO ROW',d,a)
        if b==o: say('EQUAL TO HEAD (apsrc.py stops)',d,a); continue
        open(q,'wb').write(b); src.append(q)
hand=collections.defaultdict(list)
for q in rd('HAND.tsv'): hand[q[0].lower()].append((q[1],q[2],q[3].lower()))
x=set(hand)-set(rows); x and say('HAND OWNER NO ROW',sorted(x))
inc=RB.including_rows([q for q in src if q.startswith('rebuild/src/')],set(rows),ent); inc and say('JOINS (thin rows)',dict((a,[os.path.basename(p) for p in v]) for a,v in inc.items()))
rows=sorted(set(rows)|set(inc)); ss=RB.self_lines(); FR=RB.FR; fun={r for r in rows if FR.is_funclet(FR.row_text(r))}
tab=[l.split('\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]; tgt=collections.defaultdict(set); wit={}
for q in tab:
    if len(q)>2: tgt[q[0]].add(q[1]); wit[(q[0],q[1])]=q[2]
selfs={}; ren=[]; leq=[]; HL=[]
pl,plan=RB.planned(rows,HL,hand,P_,ss,ent,fun)
try: RB.stop_stale(rows,pl,plan,ent)
except SystemExit as e: say('BUILD STOP stale:',str(e)[-600:])
for o in rows:
    hs=P_.get(o+'#self') or ''; own=[]
    lf=RB.leaf_line(open('rebuild/src/compiled/'+ent[o]['Source'],errors='replace').read()); 
    for a,b,t in hand.get(o,[]):
        if a==hs: ren.append((a,b,o,o,True)); selfs[o]=(a,b); own.append((a,b)); continue
        t2=t if re.fullmatch('[0-9a-f]{8}',t or '') else ''; own.append((a,b)); ren.append((a,b,o,t2,False))
        xt={y for s,y in P_.get(o,[]) if s==a}
        if len(xt)>1: say('REVERT',o,a[:90],'bound at',sorted(xt))
        if t2 and xt and t2 not in xt: say('HAND TARGET',o,a[:90],'is at',sorted(xt),'not',t2)
        if not hs and b==lf: continue
        far=tgt.get(b,set())-{t2}
        if t2 and far and not RB.PER_TU.match(b) and not RB.standin(b):
            v=RB.handed_over(b,far,B,wit,P_,rows,HL,hand); far-=set(v)
            if far: say('SECOND TARGET (build puts the row back)',o,b[:110],'for',t2,'stands at',sorted(far))
    if o in fun:
        u=RB.unit_rename(o,hs or ss.get(o),plan,ent)
        if u: ren[:]=[x for x in ren if not (x[2]==o and (x[4] or x[:2]==(hs or ss.get(o),u[1])))]
        if u: selfs[o]=(hs or ss.get(o),u[1]); ren.append((selfs[o][0],u[1],o,'',True))
    if o in selfs:
        a,b=selfs[o]; far=tgt.get(b,set())-{o}
        if far and not RB.PER_TU.match(b) and not RB.standin(b):
            far-=set(RB.handed_over(b,far,B,wit,P_,rows,HL,hand)); far and say('SECOND TARGET of an own name',o,b[:110],'stands at',sorted(far))
    now=selfs[o][1] if o in selfs else hs or ss.get(o,'')
    if lf and o not in fun and RB.NUM.N(lf)!=RB.NUM.N(now): say('LEAF LINE AND OWN NAME DIFFER',o,'leaf',lf[:120],'own',now[:120])
    if o not in selfs or 1:
        c=[q for q in own if q[0]!=hs]; leq+=[(o,hs or lf,now or lf)+tuple(q) for q in c] or [(o,hs or lf,now or lf)]
json.dump({'self':selfs},open(A+f'kit_{K}.selfs.json','w'))
O=A+'o/'+K; shutil.rmtree(O,ignore_errors=True); os.makedirs(O+'/_work'); json.dump({'pairs':P_,'miss':miss},open(O+'/_work/head_pairs.json','w')); base=json.load(open(A+'base.json')); json.dump(base,open(O+'/_work/base.json','w'))
for n in RB.AUTHOR_FILES:
    if os.path.exists(I+n): shutil.copy(I+n,O)
a=types.SimpleNamespace(out=O,kit_id=K,kit=I+'KIT.tsv',harmless='',local_gate=False,_hdrs=hdrs,_vac=[],_retc=[],_num={},_pkdebt=[],_harm=[],_decl=[],_gthin=[],_hthin=[])
os.path.exists(I+'OPTION_S.tsv') and shutil.copy(I+'OPTION_S.tsv',O)
kept=[]
def dc(tch,*r):
    json.dump([c for c in tch if c[0]=='delete'],open(A+f'kit_{K}.deletes.json','w')); km={tuple(x) for x in json.load(open(A+f'kit_{K}.kept.json'))} if os.path.exists(A+f'kit_{K}.kept.json') else set()
    return [c for c in tch if not(c[0]=='delete' and (c[1],c[2]) in km)]
RB.definer_check=dc; RB.verify_moves=lambda *x:'not run'; left=[]
try: RB.assemble(a,ent,HL,rows,ren,leq,selfs,B,tab,wit,base,left)
except SystemExit as e: say('BUILD STOP',str(e)[:900])
left and say('LEFT',[(l[0].get('owner'),l[1]) for l in left][:10])
for q in add:
    b=open(q,'rb').read(); d=O+'/stage/'+q; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b); open(O+'/FILES.tsv','a').write('\t'.join([q,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+q,'add',''])+'\n')
for n in 'CATALOG_EDITS ORACLE_EDITS DESCRIPTIVE LABELS MANIFEST_RELABEL NOHOME_BOOK VT_GONE'.split():
    if os.path.exists(I+n+'.tsv') and os.path.getsize(I+n+'.tsv'): shutil.copy(I+n+'.tsv',O)
if rd('PK_DEBT.tsv') or rd('PKD.tsv'): say('PK_DEBT lines stand in the input')
if os.path.exists(I+'SELF_ADD.tsv'):
    ad=[l for l in open(I+'SELF_ADD.tsv').read().splitlines() if l]; x={l.split('\t')[0] for l in ad}; o=[l for l in open(O+'/SELF_SYMBOLS.tsv').read().splitlines() if l and l.split('\t')[0] not in x]; open(O+'/SELF_SYMBOLS.tsv','w').write('\n'.join(o+ad)+'\n')
if os.path.exists(I+'RESIDUAL_ADD.txt'): open(O+'/RESIDUAL_OK.tsv','a').write(open(I+'RESIDUAL_ADD.txt').read())
pr=open(O+'/EXPECTED_MOVES.tsv').read().splitlines()[1:]; em={l.split('\t')[0]:l for l in pr}; ea={q[0]:'\t'.join(q[:3]) for q in rd('EXPECTED_ADD.tsv')} ; 
raw=open(I+'EXPECTED_ADD.tsv').read().splitlines() if os.path.exists(I+'EXPECTED_ADD.tsv') else []; raw and raw[0].startswith('0') and ea.update({raw[0].split('\t')[0]:raw[0]}); raw and raw[0].startswith('0') and say('EXPECTED_ADD.tsv has no header line')
[say('PREDICTED BY THE BUILD, OTHER IN EXPECTED_ADD',em[x],ea[x]) for x in em if x in ea and em[x]!=ea[x]]
em.update(ea); [em.pop(x,None) for x in (open(I+'DROP.txt').read().split() if os.path.exists(I+'DROP.txt') else [])]; open(O+'/EXPECTED_MOVES.tsv','w').write('address\tfrom\tto\n'+''.join(em[x]+'\n' for x in sorted(em)))
fx=A+f'fix/{K}.py'
if os.path.exists(fx): exec(open(fx).read()); say('WITH MY TRIAL FIX',fx)
# names that change in the objects, against HAND.tsv
sys.path.insert(0,S+'lanes/CB3/in/C_NEWROWS_1/control'); import fill_bytes as F
H=S+(f'lanes/CB3/nv/vtp/{K}/h/' if L=='CB3' else f'lanes/CD2/{f}/obj/h/'); N=H[:-2]+'n/'; NA=RB.NUM.N; bad=[]; ns=0
def fn(p,nm):
    d,sec,sy=F.read(p)
    for x in sy.values():
        if x[2]>0 and NA(x[0])==NA(nm):
            h=sec[x[2]-1]; return [(struct.unpack_from('<I',d,h[5]+10*i)[0],sy[struct.unpack_from('<I',d,h[5]+10*i+4)[0]][0]) for i in range(h[7])]
for o in rows:
    if o in fun or not os.path.exists(N+o+'.obj') or not os.path.exists(H+o+'.obj'): ns+=1; continue
    hs=P_.get(o+'#self') or ss.get(o,''); nn=RB.leaf_line(open(I+f'src/{o}.cpp',errors='replace').read()) if os.path.exists(I+f'src/{o}.cpp') else ''; nn=nn or (selfs[o][1] if o in selfs else hs)
    try: x,y=fn(H+o+'.obj',hs),fn(N+o+'.obj',nn)
    except Exception as e: bad.append((o,'unreadable',str(e)[:60])); continue
    if x is None or y is None: bad.append((o,'own function not found','HEAD' if x is None else 'kit')); continue
    if len(x)!=len(y): bad.append((o,'relocations',len(x),len(y))); continue
    hm={(NA(p),NA(q)) for p,q,_ in hand.get(o,[])}|({(NA(selfs[o][0]),NA(selfs[o][1]))} if o in selfs else set())
    for (p,q),(p2,q2) in zip(sorted(x),sorted(y)):
        if NA(q)!=NA(q2) and (NA(q),NA(q2)) not in hm and not re.match(r'\$|__real|\?\?_C|_\$|\.|__ehhandler|__unwind|__catch',q): bad.append((o,q[:140],q2[:140]))
say('rows',len(rows),'no object to compare',ns,'names that change without a HAND line',len(set(bad))); [say('   NOHAND',*x) for x in sorted(set(map(tuple,bad)))[:40]]
R=T+'/rebuild/candidates/manual/naming/link_first/agents/C/kits/'+K; sh('git','checkout','-q','--','.'); sh('git','clean','-fdq','rebuild/src','rebuild/tests','rebuild/include','rebuild/oracles','rebuild/manifest','ghidra_out'); shutil.rmtree(O+'/_work'); shutil.rmtree(R,ignore_errors=True); os.makedirs(os.path.dirname(R),exist_ok=True); shutil.move(O,R); say('KIT READY',K)
