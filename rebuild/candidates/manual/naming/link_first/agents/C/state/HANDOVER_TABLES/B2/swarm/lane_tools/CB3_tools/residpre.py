# residpre.py KIT...: before the build: removed names (HAND old, self lines) that landed sources outside the kit still spell (whole decorated name); land_check 3b stops on them unless RESIDUAL_OK has the reason. in comments only -> RESIDUAL_ADD.txt line after reading
import os,sys,re,subprocess
L=os.environ['L']; W=L+'/ht'
for K in sys.argv[1:]:
    rows={x.strip() for x in open(f'{L}/in/{K}/rows.txt')}; H=[l.split('\t') for l in open(f'{L}/in/{K}/HAND.tsv').read().splitlines()[1:]]
    old={q[1] for q in H if q[0]==q[3] and len(q[1])>4}
    if not old: print(K,'no self renames'); continue
    open(L+'/nv/resid.pat','w').write('\n'.join(sorted(old))+'\n')
    o=subprocess.run(['grep','-rnFf',L+'/nv/resid.pat',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout
    R={}
    for l in o.splitlines():
        p,n,t=l.split(':',2); a=re.search(r'([0-9a-f]{8})\.cpp$',p)
        if a and a[1] in rows: continue
        for s in old:
            if s in t: R.setdefault(s,[]).append((a[1] if a else p,'comment' if t.lstrip().startswith('//') else 'CODE'))
    print(K,len(old),'old names,',len(R),'outside')
    for s,v in R.items(): print('  ',s[:100],len(v),'CODE',[a for a,b in v if b=='CODE'][:8])
