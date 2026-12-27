"""lencheck.py KIT : the byte count that a staged source states for its own address against HEAD's statement and the catalogue's length"""
import re,os,glob,sys,csv
S=os.environ['S'];K=S+'/codex_review/kits/'+sys.argv[1]+'/stage/'; R=S+'/wt_coord/'
cat={}
for r in csv.DictReader(open(R+'rebuild/manifest/functions.tsv',errors='replace'),delimiter='\t') if os.path.exists(R+'rebuild/manifest/functions.tsv') else []: cat[(r.get('address') or '').lower().replace('0x','').zfill(8)]=r.get('length') or r.get('size')
b=n0=0
for p in glob.glob(K+'rebuild/src/**/*.cpp',recursive=True):
    a=p[-12:-4]; pat=r'0x%s\W{1,3}(?:oracle )?(?:length )?(\d+) bytes'%a
    n=re.search(pat,open(p,errors='replace').read(),re.I)
    if not n: continue
    n0+=1; h=R+p[len(K):]; m=re.search(pat,open(h,errors='replace').read(),re.I) if os.path.exists(h) else None
    v=[x for x in (m and m[1],cat.get(a)) if x]
    if any(x!=n[1] for x in v): print(a,'kit',n[1],'other',v); b+=1
print('stated',n0,'differ',b,'catalogue',len(cat))
