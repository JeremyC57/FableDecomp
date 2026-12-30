# outpairs.py KITINPUT..: homes of a kit that get another own name while landed rows OUTSIDE the kit call or define the old one (census of wt_census). BREAKS = the pair fits at HEAD
import sys,os,glob,re,csv
S='SCRATCH'; W=S+'/wt_census'; os.chdir(W)
sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch']; import census_pairs as CP
ent=CP.catalog('.'); out,miss=CP.pairs('.',S+'/census/cache',set(ent)); bare=lambda s: re.sub(r'\?A0x[0-9a-f]*',"?A0x",s)
use={}   # name -> rows that hold it
for a,v in out.items():
    if a.endswith('#self'): continue
    for p in (v.items() if isinstance(v,dict) else v):
        n=p[0] if isinstance(p,(tuple,list)) else p
        use.setdefault(n,set()).add(a)
for I in sys.argv[1:]:
    rows={os.path.basename(f)[:8] for f in glob.glob(I+'/src/*.cpp')}; n=0
    for r in csv.DictReader(open(I+'/HAND.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
        o,old,new,t=r['owner'],r.get('old') or '',r.get('new') or '',(r.get('target') or '').lower()
        if t!=o or not old or bare(old)==bare(new) or old.startswith('__ehhandler'): continue
        w=sorted(use.get(old,set())-rows-{o})
        if w: n+=1; print('BREAKS',t,'old',old[:150],'new',new[:150],'outside',' '.join(w[:12]),len(w),sep='\t')
    print(os.path.basename(I),'homes whose old name stays outside:',n)
