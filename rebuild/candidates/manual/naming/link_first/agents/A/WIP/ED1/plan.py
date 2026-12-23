"""plan.py GROUP : my open rows of an RS5 group with the lists that also want them (ROWS.tsv col 3) and how many edits RS2/RS3/RS6 have for each; claims of B/C checked in ROWS col 4"""
import csv,os,re,sys,collections,glob
S=os.environ['S']; mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}; csv.field_size_limit(10**9)
RW={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ROWS.tsv')}
done=set()
for f in glob.glob(os.environ['KEEP']+'/*/rows.txt'): done|=set(open(f).read().split())
E=collections.defaultdict(list)
for R in ('RS2','RS3','RS4','RS5','RS6'):
    p=S+'/research/%s/EDITS.tsv'%R
    if not os.path.exists(p): continue
    for r in csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=3):
        m=re.search(r'_([0-9a-f]{8})\.cpp$',r.get('file_or_row') or r.get('file') or '')
        if m: E[m[1]].append((R,r.get('group'),r.get('kind'),(r.get('old') or '')[:60],(r.get('new') or '')[:70]))
G=sys.argv[1]; rows=[a for a in E if any(x[0]=='RS5' and x[1]==G for x in E[a]) and a in mine and a not in done]; C=collections.Counter()
for a in sorted(rows):
    o=[x for x in E[a] if not(x[0]=='RS5' and x[1]==G)]; k=','.join(sorted({x[0]+':'+str(x[1])+':'+str(x[2]) for x in o})); C[k]+=1
    if len(sys.argv)>2: print(a,RW.get(a,['','','','',''])[2:],o)
print(len(rows),'open rows'); 
for k,n in C.most_common(40): print(n,k or 'RS5 only')
