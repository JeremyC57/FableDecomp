# step56.py KIT: run in the tree where the pre-check left the kit applied. Mirrors gate step 5 (new NEQ / no-home copies per row against its HEAD text) and runs step 6b's strongdef_check.py
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from concurrent.futures import ThreadPoolExecutor as TP
from lib import *
k=sys.argv[1]; K=os.environ['KITS']+'/'+k; O=L+'/s56_'+k; KT=LT+'/coordinator/kit'; NH='rebuild/oracles/nohome_copies.tsv'; os.makedirs(O+'/own_head',exist_ok=True); os.makedirs(O+'/dc',exist_ok=True)
rd_=lambda f:list(csv.DictReader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE)) if os.path.exists(f) and os.path.getsize(f) else []
F=rd_(K+'/FILES.tsv'); rows=[re.search(r'_([0-9a-f]{8})\.cpp$',r['staged_path'])[1] for r in F if r['staged_path'].startswith('rebuild/src/compiled/')]
ss={}
for f in ('SELF_SYMBOLS.tsv','OWNERS.tsv'):
    for l in open(K+'/'+f).read().split('\n') if os.path.exists(K+'/'+f) else []:
        q=l.split('\t'); 
        if len(q)>1: ss.setdefault(q[0],q[1])
ren={}; tg={}
for r in rd_(K+'/TABLE_CHANGES.tsv'):
    if r['action']=='replace': a,b=r['symbol'].split(' -> '); ren[a]=b; tg.setdefault(a,[]).append(r['target'])
hl={l.split('\t')[0]:l.split('\t')[1] for l in (open(K+'/HEAD_LEAF.tsv').read().split('\n') if os.path.exists(K+'/HEAD_LEAF.tsv') else []) if '\t' in l}
for r in rd_(K+'/LEAFEQ.tsv'): hl.setdefault(r['address'],r['head_leaf'])
rn={}
for r in open(K+'/RENAMED.tsv').read().split('\n') if os.path.exists(K+'/RENAMED.tsv') else []:
    q=r.split('\t'); 
    if len(q)>1: rn.setdefault(q[1],q[0])
debt={(r['address'],r['symbol']):r['emitter'] for r in rd_(K+'/PK_DEBT.tsv')}
def pk(o,a,l): return [x.split('\t') for x in subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,a,'--leaf='+l,'--tsv','--nohome='+NH,'--reach-vtables','--class-tables'],capture_output=True,text=True,cwd=W).stdout.split('\n') if x and x[0]!='#']
def cmp_(s,a,b,*more): return subprocess.run(['python3',KT+'/comdat_cmp.py',s,a,b,*more],capture_output=True,cwd=W).returncode==0
def anon(o,h):
    # the ?A0x hash of (new object, HEAD's object) by the gate's own anon_hash.py (A, beae3e4bac); a tree without that file: None, and the names are compared as they are
    if not os.path.exists(KT+'/anon_hash.py') or not os.path.exists(h): return None
    r=subprocess.run(['python3',KT+'/anon_hash.py',o,h],capture_output=True,text=True,cwd=W)
    if r.returncode: raise SystemExit('STOP anon_hash '+o+' '+(r.stdout+r.stderr)[-300:])
    return r.stdout.split() or None
print(subprocess.run([sys.executable,L+'/v12/one03/t/ownhead.py',k,O+'/own_head'],capture_output=True,text=True).stdout.strip())
def go(a):
    d='%s/lv/%s/%s/%s'%(O,a[:2],a[2:4],a); os.makedirs(d,exist_ok=True); o=d+'/%s.obj'%a; h=O+'/own_head/%s.obj'%a; out=[]
    r=cc(src(a),o,flags(a)); 
    if not os.path.exists(o): return [(a,'COMPILE',str(r)[-300:])]
    l=ss.get(a) or ''; 
    if not l: out.append((a,'NOTE no self line'))
    n=pk(o,a,l or 'none'); H=pk(h,a,hl.get(a) or rn.get(a) or l or 'none') if os.path.exists(h) else []; ah=anon(o,h); new_=lambda s:s.replace('?A0x'+ah[1],'?A0x'+ah[0]) if ah else s; hs={new_(ren.get(x[-1],x[-1])):x for x in H}; inv={v:k_ for k_,v in ren.items()}
    for x in n:
        s=x[-1]; bad=x[0] in('NEQ','NEQ_AMBIG','NOHOME_NEQ') or (x[0]=='NOADDR' and x[4]=='pickany' and 'y' in x[7:9])
        if not bad: continue
        if s in hs and x[0] in('NEQ','NEQ_AMBIG'):
            if not subprocess.run(['python3',KT+'/debt_changed.py',K,a,o,h,O+'/dc'],input=s+'\n',capture_output=True,text=True,cwd=W).stdout.strip(): out.append((a,'HEAD debt, unchanged',x[2],s)); continue
        elif s in hs and (s in inv or cmp_(s,o,h,*(['--sym-b='+hs[s][-1],'--norm-anon'] if ah else []))): continue
        e=debt.get((a,s))
        if e:
            eo=O+'/own_head/_e_%s.obj'%e; cc(src(e),eo,flags(e))
            if cmp_(s,o,eo): out.append((a,'debt ok',s)); continue
        out.append((a,'STOP',*x))
    return out
for a in (l.strip() for l in open(K+'/rows.txt')):                # rows of the kit without a staged source: their HEAD object for step 6
    h=O+'/own_head/%s.obj'%a
    if a and a not in rows and not os.path.exists(h):
        t_=W+'/'+os.path.dirname(src(a))+'/_h_%s.cpp'%a; open(t_,'w').write(head(src(a)))
        try: cc(os.path.relpath(t_,W),h,flags(a))
        finally: os.unlink(t_)
with TP(3) as ex:
    for r in ex.map(go,rows):
        for x in r: print(*x,flush=True)
print('step5',k,len(rows),'rows done',flush=True)
r=subprocess.run(['python3',KT+'/strongdef_check.py',K,O]+rows,capture_output=True,text=True,cwd=W); print(r.stdout[-5000:],r.stderr[-1500:]); print('strongdef exit',r.returncode)
with open(O+'/selection_in.tsv','w') as f:
    for a in rows: f.write('\t'.join((a,O+'/own_head/%s.obj'%a,'%s/lv/%s/%s/%s/%s.obj'%(O,a[:2],a[2:4],a,a),hl.get(a) or rn.get(a) or ss.get(a,''),ss.get(a,'')))+'\n')
r=subprocess.run(['python3',KT+'/home_change.py','--report',K,O+'/selection_in.tsv'],capture_output=True,text=True,cwd=W); print(r.stdout,r.stderr[-500:])
