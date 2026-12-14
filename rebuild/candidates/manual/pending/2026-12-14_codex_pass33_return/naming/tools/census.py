# census.py <groupdir> [cap] : residual-binder census for every table line the group deletes. Candidates = landed rows outside the group
# whose source text names the target address; their HEAD objects are compiled (vland) and their leaf relocations read (pairs.py).
# Writes CENSUS.tsv (symbol target old_witness residual_binders n_candidates capped) and TABLE_CHANGES.tsv (delete -> rewitness where a
# residual binder exists).
import sys,os,re,subprocess,collections,json
G=sys.argv[1]; cap=int(sys.argv[2]) if len(sys.argv)>2 else 80; R='/home/user/FableDecomp'; S=os.environ['S']; LT=R+'/tools/decomp_pipeline/linux_lane/lane_tools'
raw=[l.split('\t') for l in open(G+'/TABLE_CHANGES.raw.tsv').read().splitlines()[1:]]
grp=set(l.split('\t')[0] for l in open(G+'/units.tsv').read().splitlines() if l.strip())
dels=[x for x in raw if x[0]=='delete']; tg=sorted(set(x[2] for x in dels))
cand=collections.defaultdict(set); capped=set()
for t in tg:
    r=subprocess.run(['grep','-rliE',f'(0x)?0*{t.lstrip("0")}\\b',R+'/rebuild/src/compiled','--include=*.cpp'],capture_output=True,text=True)
    c=set()
    for f in r.stdout.splitlines():
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if m and m.group(1) not in grp and m.group(1)!=t: c.add(m.group(1))
    if len(c)>cap: capped.add(t); c=set(sorted(c)[:cap])
    cand[t]=c
allc=sorted(set().union(*cand.values())) if cand else []
os.makedirs(G+'/cen',exist_ok=True); P=collections.defaultdict(set)
if allc:
    subprocess.run(['python3',LT+'/recheck.py',G+'/cen']+allc,cwd=R,stdout=open(G+'/cen/recheck.log','w'))
    e=dict(os.environ,LANDVERIFY_WORK=G+'/wcen'); e.pop('LANDVERIFY_STRICT_HEADERS',None); e.pop('LANDVERIFY_STRICT_LEAF',None)
    subprocess.run(['timeout','7200','python3',LT+'/vland.py',G+'/cen/payload.json',G+'/cen/oracle.tsv','--recheck-landed'],cwd=R,env=e,stdout=open(G+'/cen/grade.log','w'),stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL)
    subprocess.run(['python3',S+'/naming/tools/pairs.py',G,'cen'],stdout=subprocess.DEVNULL)
    for l in open(G+'/PAIRS_cen.tsv').read().splitlines()[1:]:
        a,s,t=l.split('\t'); P[(s,t)].add(a)
out=['symbol\ttarget\told_witness\tresidual_binders\tn_candidates\tcapped']; tc=['action\tsymbol\ttarget\twitness\tnote']
for x in raw:
    if x[0]!='delete': tc.append('\t'.join(x[:4]+['naming'])); continue
    s,t,a=x[1],x[2],x[3]; res=sorted(P.get((s,t),()))
    out.append(f'{s}\t{t}\t{a}\t{",".join(res) or "-"}\t{len(cand[t])}\t{"y" if t in capped else "n"}')
    if res: tc.append(f'rewitness\t{s}\t{t}\t{res[0]}\tnaming: residual binder(s) {",".join(res)}')
    else: tc.append(f'delete\t{s}\t{t}\t{a}\tnaming')
open(G+'/CENSUS.tsv','w').write('\n'.join(out)+'\n'); open(G+'/TABLE_CHANGES.tsv','w').write('\n'.join(tc)+'\n')
print(len(dels),'deletes;',len(allc),'candidates compiled;',sum(1 for l in out[1:] if l.split('\t')[3]!='-'),'with residual binders; capped:',sorted(capped))
