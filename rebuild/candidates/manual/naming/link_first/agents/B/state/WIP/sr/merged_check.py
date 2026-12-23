#!/usr/bin/env python3
"""merged_check.py [SRn...] : grade every recipe against the merged header tree ($S/sr/merge/x) and compare with its own lane's RECHECK.tsv.
-> $S/sr/merge/MERGED_CHECK.tsv : lane address grade_lane grade_merged new_neq_lane neq_gained verdict. SAME = same grade; NEQ_MORE / REGRESSED need a look. Resumable: rows already in the file are skipped."""
import sys,os,re,glob,subprocess,shutil,csv
from concurrent.futures import ThreadPoolExecutor
S='/opt/fable_lane'; M=S+'/sr/merge'; X=M+'/x'; OUT=M+'/MERGED_CHECK.tsv'; lanes=sys.argv[1:] or [f'SR{i}' for i in range(1,13)]
TW={'FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_HANDLE_SIZE_BODY':'FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY','FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_RELEASE_SIZE_BODY':'FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY','FABLE_RETAIL_CANIMFILTERNOGROUP_SIZE_DTOR':'FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY'}
done={tuple(l.split('\t')[:2]) for l in open(OUT)} if os.path.exists(OUT) else set(); o=open(OUT,'a')
def one(j):
    sr,a,f=j; w=f'{M}/w/{sr}_{a}'; os.makedirs(w,exist_ok=True); t=open(f,encoding='utf-8',errors='replace').read().replace('\r','')
    for x,y in TW.items(): t=t.replace(x,y)
    open(w+'/s.cpp','w',encoding='utf-8').write(t); fl=re.search(r'^//\s*Flags:[ \t]*(.*)',t,re.M)
    r={}
    for tag,root in (('merged',X),('lane',f'{S}/sr/{sr}/x')):
        if tag=='lane' and r['merged'][0] in('MATCH','RELOCATION_MATCH') and not r['merged'][1]: r['lane']=r['merged']; break   # clean in the merged tree: nothing to compare
        d=w+'/'+tag; os.makedirs(d,exist_ok=True); src=w+'/s.cpp' if tag=='merged' else f
        c=f'source {S}/sr/{sr}/env.sh; export FABLE_ROOT={root}; cd {root}; {S}/sr/flock_probe timeout -k 5 100 nice -n 15 python3 -I -B $LT/pk_all/one.py {src} {a} {d} {fl.group(1) if fl else ""}'
        t2=subprocess.run(['bash','-c',c],capture_output=True,text=True).stdout; g=re.search(r'^grade (\S+)',t2,re.M)
        r[tag]=(g.group(1) if g else 'ERROR',{l.split()[-1] for l in t2.split('# old checker')[0].splitlines() if re.match(r'\s+NEQ',l)})
    ok=('MATCH','RELOCATION_MATCH'); L,N=r['lane'],r['merged']; gain=sorted(N[1]-L[1])
    v='REGRESSED' if N[0]!=L[0] else 'NEQ_MORE' if gain else 'SAME'
    shutil.rmtree(w,ignore_errors=True); return '\t'.join([sr,a,L[0],N[0],str(len(L[1])),str(len(gain)),v,' '.join(gain)[:260]])+'\n'
J=[]
for sr in lanes:
    for f in sorted(glob.glob(f'{S}/sr/{sr}/recipes/*.cpp')):
        m=re.search(r'(?:^|_|/)([0-9a-f]{8})\.cpp$',f)
        if m and (sr,m[1]) not in done: J.append((sr,m[1],F if os.path.exists(F:=f'{S}/sr/merge_fix/recipes/{m[1]}.cpp') else f))   # merge_fix/: recipes adapted to the merged headers
print(len(J),'to do',flush=True)
with ThreadPoolExecutor(3) as ex:
    for l in ex.map(one,J): o.write(l); o.flush()
print('MERGED_CHECK_DONE',flush=True)
