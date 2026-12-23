"""stage2.py A|B MAXCOMPILES MAXSECONDS
A: clusters with a cure proven in stage 1: that cure on every free row (then the cluster's other proven cure, or the first fitting candidate).
B: clusters never probed, largest first, at most 2 tries per copy.
One text per row (tmp/s2/<addr>.cpp), result in tmp/s2/<addr>.json, patch in diffs/<addr>.diff; edits that only add an unlanded pick-any copy in tmp/s2 'cond'."""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
from held import held
P,MAXC,MAXS=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]); t0=time.time(); SD=ME+'/tmp/s2/'
N=lambda:sum(1 for _ in open(ME+'/tmp/COUNT')); n0=N()
FAM=re.compile(r'^\?\?(_G|1)(CEngineSubPrimitiveBase|C3DAnimation\w*|CVertexBufferWin32)@@')
G=collections.defaultdict(list)
for l in open(ME+'/tmp/clusters.tsv').read().splitlines(): k,n,a,h=l.split('\t'); G[k].append((n,a,h))
CURE=collections.defaultdict(list); PROBED=set(); BYFN=collections.defaultdict(list)
for f in('stage1','stage1b','stage1c'):
    for l in open(ME+'/tmp/%s.jsonl'%f):
        r=json.loads(l)
        if r['res']: PROBED.add(r['key'])
        for x in r['res']:
            c=[(y[0],y[1]) for y in x.get('cure') or []]+[('COND',w[0],w[1]) for w in x.get('why',[]) if w[2].startswith('others change: +') and all(m[0]=='+' for m in w[2][15:].split())]
            for y in c:
                y=y if y[0]!='COND' else (y[1],y[2])
                if y not in CURE[r['key']]: CURE[r['key']].append(y)
                fn=r['key'].split('|')[0]
                if y not in BYFN[fn]: BYFN[fn].append(y)
work=collections.OrderedDict(); order=sorted(G.items(),key=lambda t:-len(t[1]))
for k,v in order:
    use=(CURE.get(k) if P=='A' else None if k in PROBED else True)
    if not use: continue
    for n,a,h in v:
        if held(a) or FAM.match(n): continue
        work.setdefault(a,[]).append((n,h,k))
RC={}
if P=='C':
    work=collections.OrderedDict(); hm={(q[0],q[2]):q[1] for q in (l.split('\t') for l in open(ME+'/tmp/copies.tsv').read().splitlines()[1:])}
    for n,a,c in json.load(open(ME+'/tmp/rs4_todo.json')):
        if held(a) or FAM.match(n): continue
        RC[(n,a)]=c; work.setdefault(a,[]).append((n,hm[(n,a)],CL.get((n,a),'')))
def lost(m): return not [h for h in ADDR.get(m,()) if h in CAT]
stat=collections.Counter(); part0=N(); warned=False
print('rows',len(work),'copies',sum(map(len,work.values())),flush=True)
for a,todo in work.items():
    if N()-n0>=MAXC or time.time()-t0>MAXS: print('STOP limit',N()-n0,round(time.time()-t0)); break
    jp=SD+a+'.json'; J=json.load(open(jp)) if os.path.exists(jp) else dict(addr=a,parts=[],edits=[],cond=[],why={},state={})
    if P in J['parts']: continue
    base=funcs(opath(a)); diff=COP[a]; o=own(a,base); t=open(SD+a+'.cpp').read() if os.path.exists(SD+a+'.cpp') else source(a)
    J['state']=J['state'] or {n:'diff' for n in diff}; left=sum(s not in('eq','gone') for s in J['state'].values())
    for n,h,k in todo:
        if J['state'][n] in('eq','gone'): stat['by another edit']+=1; continue
        ln=CURE.get(k) or BYFN.get(k.split('|')[0]) or []; ln=[gen(*y) for y in ln]
        try: r0=pp.parse(pp.pre(a,src=t)[0]); C=cands(a,t,n,h,o,r0,ln,12)
        except Exception as x: J['why'][n]=[('candidates','','error '+repr(x)[:80])]; stat['error']+=1; continue
        C=[c for c in C if c[0] not in('shared_std','bodies_of_home')]
        if P=='C':
            C=[c for c in C if c[0] in('declare_local','declare_local_ctors') and any(x=='auto_declare' for x in RC[(n,a)]) or c[0]=='dtor_implicit' and 'auto_nodtor' in RC[(n,a)]]+[('macro',add_defs(t,[x[7:]]),x[7:]) for x in RC[(n,a)] if x.startswith('define:')]
            C=[c for c in C if c[1] and c[1]!=t][:2]
        elif P=='A':
            kinds={g[0] for g in ln}; C=[c for c in C if c[0] in kinds][:3]
        else: C=C[:2]
        fails=list(J['why'].get(n) or []) if P=='C' else [];cond=None;seen=set()
        for kind,t2,note in C:
            if t2 in seen: continue
            seen.add(t2); r=evaluate(a,t2,base,o,diff); q=0
            while r.err and 'TIMEOUT' not in r.err and kind=='shared_header' and q<6:
                m=re.search(r"error C(?:2011|2953|2952): '([^']+)'",r.err); sp=class_span(t2,m[1].split('::')[-1]) if m else None
                if not sp: break
                t2=t2[:sp[0]]+t2[sp[1]:]; q+=1; note+=' -'+m[1]; r=evaluate(a,t2,base,o,diff)
            if r.err: fails.append((kind,note[:300],'compile: '+re.sub(r'\s+',' ',(re.findall(r'error C\d+:[^\n]*',r.err) or [r.err[-100:]])[0])[:130])); continue
            good=r.state[n] in('eq','gone')
            if good and r.ok and r.left<left:
                t=t2;left=r.left;J['state']=r.state;J['edits'].append(dict(kind=kind,note=note,for_=n,state=r.state[n],gone=r.gone,part=P)); break
            strong=[m for m in r.gone if base[m].sel in('strong',1)]
            if good and r.own and not r.changed and not strong and r.added and all(lost(m) for m in r.added) and not cond: cond=dict(kind=kind,note=note,for_=n,state=r.state[n],added=r.added,text=t2)
            fails.append((kind,note[:300],'own changes' if not r.own else 'still '+r.state[n] if not good else 'others change: '+' '.join((r.changed+['+'+x for x in r.added])[:4])[:400]))
        else:
            J['why'][n]=fails
            if cond: 
                open(SD+a+'.cond%d.cpp'%len(J['cond']),'w').write(cond.pop('text')); J['cond'].append(cond); stat['cond']+=1
            else: stat['fail']+=1
            continue
        stat['cured']+=1; J['why'].pop(n,None)
    J['parts'].append(P); json.dump(J,open(jp,'w'))
    if J['edits']:
        open(SD+a+'.cpp','w').write(t); p='rebuild/src/compiled/'+CAT[a][0]
        s=''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(source(a).splitlines(True),t.splitlines(True),'a/'+p,'b/'+p)); open(ME+'/diffs/%s.diff'%a,'w').write(s)
    if P=='B' and not warned and N()-part0>=300:
        warned=True; tot=sum(stat.values()); y=(stat['cured']+stat['by another edit'])/max(1,tot); print('first 300 compiles:',dict(stat),'rate %.3f'%y,flush=True)
        if y<0.10: print('STOP below 10 %'); break
print('END',P,dict(stat),'compiles',N()-n0,'seconds',round(time.time()-t0),flush=True)
