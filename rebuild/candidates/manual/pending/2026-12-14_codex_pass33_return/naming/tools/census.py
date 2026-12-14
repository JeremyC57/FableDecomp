# census.py <groupdir> [cap] : residual-binder census for every table line the group deletes. Candidates = landed rows outside the group
# whose source text names the target address; their HEAD objects are compiled (vland) and their leaf relocations read (pairs.py).
# Writes CENSUS.tsv (symbol target old_witness residual_binders n_candidates capped) and TABLE_CHANGES.tsv (delete -> rewitness where a
# residual binder exists).
import sys,os,re,subprocess,collections,json
assert os.environ.get('FABLE_VC71') and os.path.exists(os.environ['FABLE_VC71']), 'lane env not sourced (FABLE_VC71): the census cannot compile'
G=sys.argv[1]; cap=int(sys.argv[2]) if len(sys.argv)>2 else 80; R='/home/user/FableDecomp'; S=os.environ['S']; LT=R+'/tools/decomp_pipeline/linux_lane/lane_tools'
raw=[l.split('\t') for l in open(G+'/TABLE_CHANGES.raw.tsv').read().splitlines()[1:]]
grp=set(l.split('\t')[0] for l in open(G+'/units.tsv').read().splitlines() if l.strip())
dels=[x for x in raw if x[0]=='delete']; tg=sorted(set(x[2] for x in dels))
cand=collections.defaultdict(set); capped=set()
# index: one pass over the landed sources. A binder of the old spelling must declare it, so a candidate names the old leaf identifier;
# candidates = sources naming (target address AND identifier), plus every source naming the identifier when it is distinctive (<= cap files)
syms=sorted(set(x[1] for x in dels if x[1].startswith('?')))
qn={}
for i in range(0,len(syms),300):
    o=subprocess.run(['python3',LT+'/c32x/tools/qname.py']+syms[i:i+300],capture_output=True,text=True).stdout.splitlines()
    for s,l in zip(syms[i:i+300],o): qn[s]=(l.split('\t')+[''])[:2]
def ident(s):
    c,n=qn.get(s,('',''))
    n=re.sub(r'<.*','',n).lstrip('~'); c=re.sub(r'<.*','',c).split('::')[-1]
    if not re.fullmatch(r'\w+',n or '') or n.startswith('operator'): n=c
    return n if re.fullmatch(r'\w{3,}',n or '') else ''
need_id=set(ident(x[1]) for x in dels)-{''}; need_t=set(tg)
by_id=collections.defaultdict(set); by_t=collections.defaultdict(set)
hre=re.compile(r'(?<![0-9A-Za-z])(?:0x)?0{0,2}([0-9A-Fa-f]{6,8})(?![0-9A-Za-z])')
wre=re.compile(r'\w+')
norm={t.lstrip('0'):t for t in need_t}
for d,_,fs in os.walk(R+'/rebuild/src/compiled'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if not m or m.group(1) in grp: continue
        try: txt=open(d+'/'+f,errors='replace').read()
        except OSError: continue
        a=m.group(1)
        for w in need_id.intersection(wre.findall(txt)): by_id[w].add(a)
        for h in set(x.lower().lstrip('0') for x in hre.findall(txt)):
            if h in norm: by_t[norm[h]].add(a)
for x in dels:
    s,t=x[1],x[2]; i=ident(s)
    if not i: c=by_t[t]-{t}
    else:
        c=(by_t[t]&by_id[i])-{t}          # never capped: every landed source naming the address and the old identifier
        if len(by_id[i])<=cap: c|=by_id[i]-{t}
    cand[t]|=c
allc=sorted(set().union(*cand.values())) if cand else []
os.makedirs(G+'/cen',exist_ok=True); P=collections.defaultdict(set)
# cache of candidate pairs, keyed by address + sha1 of the landed source (a landed change invalidates the entry)
import hashlib,glob
CACHE=S+'/naming/cencache'; os.makedirs(CACHE,exist_ok=True)
def key(a):
    f=glob.glob(f'{R}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')
    return hashlib.sha1(open(f[0],'rb').read()).hexdigest() if len(f)==1 else None
keys={a:key(a) for a in allc}; todo=[]
for a in allc:
    p=f'{CACHE}/{a}.{keys[a]}.tsv'
    if keys[a] and os.path.exists(p):
        for l in open(p).read().splitlines():
            s,t=l.split('\t'); P[(s,t)].add(a)
    else: todo.append(a)
if todo:
    subprocess.run(['python3',LT+'/recheck.py',G+'/cen']+todo,cwd=R,stdout=open(G+'/cen/recheck.log','w'))
    NPAR=int(os.environ.get('CENSUS_PAR','3'))
    pl=json.load(open(G+'/cen/payload.json'))['result']['authored']
    for x in pl: x['test_cpp']='int main(){return 0;}\n'
    json.dump({'result':{'authored':pl}},open(G+'/cen/payload.json','w'))
    procs=[]
    for k in range(NPAR):
        part=pl[k::NPAR]
        if not part: continue
        json.dump({'result':{'authored':part}},open(f'{G}/cen/payload_{k}.json','w'))
        e=dict(os.environ,LANDVERIFY_WORK=f'{G}/wcen'); e.pop('LANDVERIFY_STRICT_HEADERS',None); e.pop('LANDVERIFY_STRICT_LEAF',None)
        procs.append(subprocess.Popen(['timeout','14400','python3',LT+'/vland.py',f'{G}/cen/payload_{k}.json',G+'/cen/oracle.tsv','--recheck-landed'],cwd=R,env=e,stdout=open(f'{G}/cen/grade_{k}.log','w'),stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL))
    for p in procs: p.wait()
    subprocess.run(['python3',S+'/naming/tools/pairs.py',G,'cen'],stdout=subprocess.DEVNULL)
    got=collections.defaultdict(list)
    for l in open(G+'/PAIRS_cen.tsv').read().splitlines()[1:]:
        a,s,t=l.split('\t'); P[(s,t)].add(a); got[a].append(f'{s}\t{t}')
    noobj=set(l.split('\t')[0] for l in open(G+'/PAIRS_cen.notes').read().splitlines() if 'NO_OBJECT' in l or 'EXC' in l)
    open(G+'/CENSUS_NOOBJ.txt','w').write('\n'.join(sorted(noobj))+('\n' if noobj else ''))
    if len(noobj)>max(3,len(todo)//10): raise SystemExit(f'census: {len(noobj)} of {len(todo)} candidates left no object')
    for a in todo:
        if keys[a] and a not in noobj: open(f'{CACHE}/{a}.{keys[a]}.tsv','w').write('\n'.join(got[a])+('\n' if got[a] else ''))
    import shutil; shutil.rmtree(G+'/wcen',ignore_errors=True)
out=['symbol\ttarget\told_witness\tresidual_binders\tn_candidates\tcapped']; tc=['action\tsymbol\ttarget\twitness\tnote']
for x in raw:
    if x[0]!='delete': tc.append('\t'.join(x[:4]+['naming'])); continue
    s,t,a=x[1],x[2],x[3]; res=sorted(P.get((s,t),()))
    out.append(f'{s}\t{t}\t{a}\t{",".join(res) or "-"}\t{len(cand[t])}\t{"y" if t in capped else "n"}')
    if res: tc.append(f'rewitness\t{s}\t{t}\t{res[0]}\tnaming: residual binder(s) {",".join(res)}')
    else: tc.append(f'delete\t{s}\t{t}\t{a}\tnaming')
open(G+'/CENSUS.tsv','w').write('\n'.join(out)+'\n'); open(G+'/TABLE_CHANGES.tsv','w').write('\n'.join(tc)+'\n')
print(len(dels),'deletes;',len(allc),'candidates compiled;',sum(1 for l in out[1:] if l.split('\t')[3]!='-'),'with residual binders; capped:',sorted(capped))
