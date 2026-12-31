# fresh.py KIT: FILES.tsv column 6 against origin/FullDecomp-C (no tree); files the kit shares with other kits that wait in $KITS (their FILES.tsv)
from lib import *
import hashlib,glob
k=sys.argv[1]; n=0; P=set()
for r in csv.DictReader(open(os.environ['KITS']+'/%s/FILES.tsv'%k),delimiter='\t'):
    P.add(r['staged_path']); g=subprocess.run(['git','show',os.environ.get('BASEREF','origin/FullDecomp-C')+':'+r['staged_path']],capture_output=True); h=hashlib.sha1(g.stdout).hexdigest() if g.returncode==0 else '-'
    if h!=r['head_sha1'] and not(r['kind']=='add' and h=='-'): n+=1; print(k,r['kind'],r['staged_path'],r['head_sha1'][:8])
print(k,'files',len(P),'changed',n)
done=subprocess.run(['git','log','-3000','--format=%s',os.environ.get('BASEREF','origin/FullDecomp-C')],capture_output=True,text=True).stdout
for f in glob.glob(os.environ['KITS']+'/*/FILES.tsv'):
    o=f.split('/')[-2]
    if o==k or 'LF kit %s)'%o in done: continue
    q={r['staged_path'] for r in csv.DictReader(open(f),delimiter='\t') if r.get('staged_path')}&P
    if q: print('SHARED with',o,len(q),sorted(q)[:4])
