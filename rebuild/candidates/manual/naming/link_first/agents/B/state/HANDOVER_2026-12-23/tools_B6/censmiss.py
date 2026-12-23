"""censmiss.py KDIR... : rows outside a kit that the builder's text census would hit for a deleted spelling and that have no census entry at HEAD (needs KDIR/out from a build, or the KIT sheet's old names)"""
import sys,os,re,json,subprocess,csv,glob
os.chdir(os.environ['W']); sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
ent=CP.catalog('.'); src2a={'rebuild/src/compiled/'+kv['Source']:a for a,kv in ent.items()}; need=set()
P,miss=CP.pairs('.',os.environ['FABLE_CENSUS_CACHE'],ent=ent); miss=set(miss)
for K in sys.argv[1:]:
    mine={os.path.basename(f)[:-4] for f in glob.glob(K+'/src/*.cpp')+glob.glob(K+'/thin/*.cpp')}; X=set()
    for a in mine:
        X|={s for s,t in P.get(a,[])}|({P[a+'#self']} if P.get(a+'#self') else set()); 
        if a in miss: need.add(a)
    KT={l.split('\t')[5] for l in open(K+'/KIT.tsv')}; T={l.split('\t')[0] for l in open(K+'/KIT.tsv')}
    X={s for a in mine for s,t in P.get(a,[]) if t in T and s not in KT}|{P[a+'#self'] for a in mine if P.get(a+'#self') and P[a+'#self'] not in KT}
    for x in X:
        dm=subprocess.run(['llvm-undname',x],capture_output=True,text=True).stdout.strip().splitlines()
        m=(re.search(r'(\w+)::(~?\w+)\(',dm[-1]) or re.search(r'(\w+)::(\w+)$',dm[-1])) if dm else None
        pat=r'\b%s::%s\b'%(m.group(1),m.group(2)) if m else re.escape(x)
        for h in subprocess.run(['grep','-rlE',pat,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split():
            a=src2a.get(h)
            if a and a not in mine and a in miss: need.add(a)
print(*sorted(need))
