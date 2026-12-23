import sys,re
sys.path.insert(0,'tools/decomp_pipeline')
import verify_and_land as V, csv, os
k=sys.argv[1]; ok=set(open(k+'/HDR_AS_HEAD.txt').read().split()) if os.path.exists(k+'/HDR_AS_HEAD.txt') else set()
for r in csv.DictReader(open(k+'/FILES.tsv'),delimiter='\t'):
    p=r['staged_path']; f=k+'/stage/'+p
    if '/src/compiled/' in p and os.path.exists(f):
        h=V.shared_header_redefinitions(open(f,encoding='utf-8',errors='replace').read()); a=p[-12:-4]
        if h: print(a,'listed' if a in ok else 'STOP',h)
print('rows listed',len(ok))
