"""strays.py KIT...: lines of the kit's row files whose address is no row of OWNERS.tsv (main, 26 Dec: a gate stopped on two stray lines). Expected 0"""
import os,re,sys
for k in sys.argv[1:]:
    d=os.environ['KITS']+'/'+k+'/'; O=set(re.findall(r'(?m)^([0-9a-f]{8})',open(d+'OWNERS.tsv').read())); R=set(re.findall(r'(?m)^([0-9a-f]{8})',open(d+'rows.txt').read())) if os.path.exists(d+'rows.txt') else O; n=0
    if R!=O: print('rows.txt v OWNERS.tsv',sorted(R^O))
    for f in ('HOME_CHANGE','LEAFEQ','LEAFEQ_SITE','VT_ACCEPT','VT_GONE','CATALOG_EDITS','TO_STRONG','DESTROYS','NUMBER_SYMBOL','TEXT_SITE'):
        if not os.path.exists(d+f+'.tsv'): continue
        for l in open(d+f+'.tsv'):
            a=l.split('\t')[0]
            if re.fullmatch('[0-9a-f]{8}',a) and a not in R: print('STRAY',k,f,l.rstrip()[:160]); n+=1
    print('strays',k,len(R),'rows',n)
