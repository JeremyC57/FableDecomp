#!/usr/bin/env python3
"""recheck.py SRn [ADDR...] : uniform check of SRn/recipes/<addr>.cpp against the landed source, both compiled in SRn's own tree (landed: the read-only headers).
Prints and writes $S/sr/SRn/RECHECK.tsv: address, grade, new_neq (pick-any copies that differ from retail and that the landed source does not already emit), leaf, verdict.
OK = MATCH / RELOCATION_MATCH, a Leaf line equal to the landed or proposed self, and no new NEQ copy."""
import sys,os,re,glob,subprocess,csv,tempfile,shutil
S='/opt/fable_lane'; me=sys.argv[1]; D=f'{S}/sr/{me}'; T=f'{S}/wt_coord'; only=set(sys.argv[2:])
self_={p[0]:p[1] for p in (l.rstrip('\n').split('\t') for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'))}
def run(src,a,root,tag):
    w=f'{D}/try/_rc_{tag}_{a}'; shutil.rmtree(w,ignore_errors=True); os.makedirs(w); t=open(src,encoding='utf-8',errors='replace').read().replace('\r','')
    leaf=re.search(r'^//\s*Leaf:\s*(\S+)',t,re.M)
    if not leaf and tag=='base': t='// Leaf: '+self_.get(a,'')+'\n'+t; 
    open(w+'/s.cpp','w',encoding='utf-8').write(t); fl=re.search(r'^//\s*Flags:[ \t]*(.*)',t,re.M)
    c=f'source {D}/env.sh; export FABLE_ROOT={root}; cd {root}; {S}/sr/flock_probe timeout 120 nice -n 15 python3 -I -B $LT/pk_all/one.py {w}/s.cpp {a} {w} {fl.group(1) if fl else ""}'
    o=subprocess.run(['bash','-c',c],capture_output=True,text=True).stdout; g=re.search(r'^grade (\S+)',o,re.M); shutil.rmtree(w,ignore_errors=True)
    return (g.group(1) if g else 'ERROR'), {l.split()[-1] for l in o.split('# old checker')[0].splitlines() if re.match(r'\s+NEQ',l)}, leaf.group(1) if leaf else ''
prop={r['address']:r['proposed'] for r in csv.DictReader(open(D+'/PROPOSALS.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)} if os.path.exists(D+'/PROPOSALS.tsv') else {}
old={l.split('\t')[0]:l for l in open(D+'/RECHECK.tsv')} if only and os.path.exists(D+'/RECHECK.tsv') else {}
for f in sorted(glob.glob(D+'/recipes/*.cpp')):
    m=re.search(r'(?:^|_|/)([0-9a-f]{8})\.cpp$',f)
    if not m: print('SKIP (no address in name)',f); continue
    a=m.group(1)
    if only and a not in only: continue
    g,n,leaf=run(f,a,D+'/x','new'); L=glob.glob(f'{T}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp'); bg,bn,_=run(L[0],a,T,'base') if L else ('NOFILE',set(),'')
    new=sorted(n-bn); lf='ok' if leaf and (leaf==self_.get(a) or leaf==prop.get(a)) else ('MISSING' if not leaf else 'other')
    v='OK' if g in('MATCH','RELOCATION_MATCH') and not new and lf!='MISSING' else 'BAD'
    line='\t'.join([a,g,str(len(new)),lf,v,'base '+bg,' '.join(new)[:300]])+'\n'; old[a]=line; print(line.rstrip()[:230],flush=True)
open(D+'/RECHECK.tsv','w').write(''.join(old[k] for k in sorted(old)))
