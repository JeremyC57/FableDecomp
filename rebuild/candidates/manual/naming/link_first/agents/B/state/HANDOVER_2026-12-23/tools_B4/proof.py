"""proof.py KIT : compile each kit row's HEAD source and staged source (kit laid over a copy of the clean worktree $W in $S/p9_b4/pf/KIT), leafeq.py with the
kit's LEAFEQ maps, pk_all on both, the new one with the kit's tables; writes KIT/logs/leafeq.txt. Read-only on $W."""
import os,re,sys,subprocess,shutil
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S'];W=os.environ['W'];LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools';k=sys.argv[1];KD=S+'/codex_review/kits/'+k;T=S+'/p9_b4/pf/'+k
os.path.islink(T+'/h') and os.unlink(T+'/h'); shutil.rmtree(T,ignore_errors=True); os.makedirs(T+'/o')
os.symlink(W,T+'/h'); D=T+'/n'; os.makedirs(D+'/rebuild')   # HEAD side reads $W itself; the new side links the sources and copies what the kit changes
subprocess.run(['cp','-rs',W+'/rebuild/src',D+'/rebuild/'],check=True)
for x in ('include','oracles','build_candidates.ps1'): subprocess.run(['cp','-r',W+'/rebuild/'+x,D+'/rebuild/'],check=True)
for x in ('tools','ghidra_out','rebuild/manifest'): os.symlink(W+'/'+x,D+'/'+x)
subprocess.run('cp -r --remove-destination %s/stage/rebuild/. %s/n/rebuild/'%(KD,T),shell=True,check=True); os.chdir(T+'/n'); subprocess.run(['python3',S+'/p9_b4/k_le/tabs.py',KD],check=True)
CT={}
for r_ in 'hn':   # each side with its own catalog: the kit's CATALOG_EDITS.tsv is applied to the new one
    CT[r_]={}
    for x in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}",open(T+'/%s/rebuild/build_candidates.ps1'%r_,encoding='utf-8-sig').read(),re.S):
        m=dict(re.findall(r"(\w+) = '([^']*)'",x[1])); CT[r_][m.get('Address')]=m
C=CT['h']
NEW={}   # rows of NEW_ROWS.tsv: HEAD has no source, so they are graded against Fable.exe (one.py) instead of leafeq
for l in open(KD+'/NEW_ROWS.tsv').read().splitlines()[1:] if os.path.exists(KD+'/NEW_ROWS.tsv') else []:
    q=l.split('\t'); NEW[q[0]]=q; CT['n'][q[0]]={'Source':q[5],'CompilerFlags':q[8],'Compiler':q[9]}; open(D+'/rebuild/oracles/auto-re-candidates.tsv','a').write('\t'.join([q[0],q[1]+'::'+q[2],q[3],q[4]])+'\n')
own=dict(l.split('\t')[:2] for l in open(KD+'/OWNERS.tsv').read().splitlines()[1:]); rows=open(KD+'/rows.txt').read().split(); LQ={}
for l in open(KD+'/LEAFEQ.tsv').read().splitlines()[1:]: q=l.split('\t'); LQ.setdefault(q[0],[]).append(q)
LQ0=set(LQ)
for l in open(KD+'/RENAME.tsv').read().splitlines()[1:]:   # a row whose own name stays has RENAME lines only (gate 7c)
    q=l.split('\t')
    if q[2] in rows and q[2] not in LQ0:
        if q[1]==own[q[2]]: LQ.setdefault(q[2],[]).insert(0,[q[2],q[0],q[1]])   # the row's own name changes and nothing else does
        else: LQ.setdefault(q[2],[]).append([q[2],own[q[2]],own[q[2]],q[0],q[1]])
SS=dict(l.split('\t')[:2] for l in open(KD+'/SELF_SYMBOLS.tsv').read().splitlines() if '\t' in l); own.update({a:SS[a] for a in NEW if a not in own})
def cc(x):
    a,r=x; kv=CT[r][a]; fl=[f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]; e=dict(os.environ,FABLE_ROOT=T+'/'+r)
    if kv.get('Compiler'): e['C32X_TOOLSET']=kv['Compiler']
    subprocess.run([S+'/p9_b4/tools/probe.sh','nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py',T+'/'+r+'/rebuild/src/compiled/'+kv['Source'],T+'/o/%s.%s.obj'%(a,r)]+fl,capture_output=True,env=e,cwd=T+'/'+r)
# the builder compiled both sides already (KDIR/out/_work/obj): its objects are taken when neither the row's source nor any header it reaches changed between the kit's base and $W
def reuse(kd):
    ob=kd+'/out/_work/obj'
    if not os.path.isdir(ob) or not os.path.exists(kd+'/BASE'): return set()
    g=subprocess.run(['git','--no-optional-locks','-C',W,'diff','--name-only',open(kd+'/BASE').read().strip(),'HEAD','--','rebuild'],capture_output=True,text=True)
    if g.returncode: return set()
    ch={os.path.basename(x) for x in g.stdout.split() if x.startswith(('rebuild/include','rebuild/src'))}; ps='rebuild/build_candidates.ps1' in g.stdout.split(); seen={}
    old=subprocess.run(['git','--no-optional-locks','-C',W,'show',open(kd+'/BASE').read().strip()+':rebuild/build_candidates.ps1'],capture_output=True,text=True,encoding='utf-8-sig').stdout if ps else ''
    OC={m.get('Address'):m for m in (dict(re.findall(r"(\w+) = '([^']*)'",x[1])) for x in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}",old,re.S))}
    def bad(f,root):
        if (f,root) in seen: return seen[f,root]
        seen[f,root]=False
        if os.path.basename(f) in ch: seen[f,root]=True; return True
        try: t=open(f,encoding='utf-8',errors='replace').read()
        except OSError: return False
        for i in re.findall(r'^\s*#\s*include\s*"([^"]+)"',t,re.M):
            for c in (root+'/rebuild/include/'+i,os.path.dirname(f)+'/'+i):
                if os.path.exists(c):
                    if bad(os.path.normpath(c),root): seen[f,root]=True; return True
                    break
        return seen[f,root]
    done=set()
    for a in rows:
        for r,e in (('h','head'),('n','new')):
            kv=CT[r].get(a)
            if a in NEW or not kv or not os.path.exists('%s/%s.%s.obj'%(ob,a,e)): continue
            if ps and any(OC.get(a,{}).get(k_,'')!=CT['h'][a].get(k_,'') for k_ in ('Source','CompilerFlags','Compiler')): continue
            if not bad(T+'/'+r+'/rebuild/src/compiled/'+kv['Source'],T+'/'+r): shutil.copy('%s/%s.%s.obj'%(ob,a,e),T+'/o/%s.%s.obj'%(a,r)); done.add((a,r))
    return done
HAVE=reuse(os.environ['KDIR']) if os.environ.get('KDIR') else set(); todo=[(a,r) for a in rows for r in 'hn' if not(r=='h' and a in NEW) and (a,r) not in HAVE]; print('objects of the build taken: %d, compiled now: %d'%(len(HAVE),len(todo)),flush=True)
with ThreadPoolExecutor(1) as x: list(x.map(cc,todo))
def neq(a,r,leaf):
    o=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',T+'/o/%s.%s.obj'%(a,r),a,'--leaf='+leaf,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=T+'/'+r,env=dict(os.environ,FABLE_ROOT=T+'/'+r,W=T+'/'+r))
    q=[l.split('\t') for l in o.stdout.splitlines() if l and not l.startswith('#')]; q=[l for l in q if len(l)>8]
    if not q and 'leaf' not in o.stdout: raise SystemExit('pk_all failed '+a+o.stderr[-300:])
    return {l[-1] for l in q if l[0] in('NEQ','NEQ_AMBIG')},{l[-1] for l in q if (l[0]=='NOADDR' or l[0].startswith('NOHOME')) and l[4]=='pickany' and 'y' in (l[7],l[8])}
def one(a):
    if a in NEW:
        w=T+'/o/new_'+a; os.makedirs(w,exist_ok=True); fl=[f for f in NEW[a][8].split() if f not in('/O2','/Oy','/W3')]
        o=subprocess.run([S+'/p9_b4/tools/probe.sh','python3','-B',LT+'/pk_all/one.py',T+'/n/rebuild/src/compiled/'+NEW[a][5],a,w]+fl,capture_output=True,text=True,cwd=T+'/n',env=dict(os.environ,FABLE_ROOT=T+'/n')).stdout
        g=re.search(r'^grade (\S+)',o,re.M); g=g[1] if g else 'NONE'; n1,u=neq(a,'n',own[a]); return a,g in('MATCH','RELOCATION_MATCH') and not n1,'new row, graded against Fable.exe: %s | NEQ new %d'%(g,len(n1))
    q=LQ.get(a,[[a,own[a],own[a]]]); hl,nl=q[0][1:3]; h,n=[T+'/o/%s.%s.obj'%(a,r) for r in 'hn']; m=T+'/o/%s.map'%a
    if not(os.path.exists(h) and os.path.exists(n)): return a,False,'no object'
    P=''.join('%s\t%s%s\n'%(x[3],x[4],'\t'+x[5] if len(x)>5 and x[5] else '') for x in q if len(x)>4 and x[3]); open(m+'k','w').write('old\tnew\n'+P+'%s\t%s\n'%(hl,nl))
    open(m,'w').write('old\tnew\n'+P+subprocess.run(['python3',LT+'/coordinator/kit/lmap.py',h,n,m+'k'],capture_output=True,text=True).stdout)
    r=subprocess.run(['python3',LT+'/coordinator/kit/leafeq.py','--retail-addr',a,h,n,hl,nl,m],capture_output=True,text=True); v=(r.stdout+r.stderr).strip().split('\n')[-1]
    (n0,_),(n1,u)=neq(a,'h',hl),neq(a,'n',nl); os.makedirs(T+'/debt',exist_ok=True); dc=subprocess.run(['python3',LT+'/coordinator/kit/debt_changed.py',KD,a,n,h,T+'/debt'],input='\n'.join(sorted(n1))+'\n',capture_output=True,text=True) if n1 else None; dq=(dc.stdout+dc.stderr[-300:]).split('\n') if dc else []; dq=[x for x in dq if x]; return a,r.returncode==0,'%s | NEQ at HEAD %d, new %d%s%s'%(v[-140:],len(n0),len(n1),', GAINED '+' '.join(sorted(n1-n0)) if n1-n0 else '',', reached copy with no address: '+' '.join(sorted(u)) if u else '')+(', DEBT CHANGED '+' '.join(dq) if dq else '')
out=[];bad=0
with ThreadPoolExecutor(3) as x:
    for a,ok,v in x.map(one,rows): bad+=not ok; out.append('%s %s %s'%(a,'EQUAL' if ok else 'NOT EQUAL',v)); print(out[-1][:330],flush=True)
out.append('LEAFEQ %d rows, %d not equal'%(len(rows),bad)); print(out[-1]); open(KD+'/logs/leafeq.txt','w').write('\n'.join(out).replace(S+'/','$S/')+'\n'); os.unlink(T+'/h'); shutil.rmtree(T+'/n')
