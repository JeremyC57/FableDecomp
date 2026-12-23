"""gained.py KIT : exit 1 when logs/leafeq.txt has a GAINED / DEBT CHANGED copy that the kit's PK_DEBT.tsv does not book"""
import sys,os,re
K=os.environ['S']+'/codex_review/kits/'+sys.argv[1]; p=K+'/PK_DEBT.tsv'; B={(q[0],q[1]) for q in (l.split('\t') for l in open(p))} if os.path.exists(p) else set(); bad=0
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import harmok; B|=harmok.named(K)
for l in open(K+'/logs/leafeq.txt'):
    if 'GAINED' not in l and 'DEBT' not in l: continue
    s=[x for m in re.findall(r'(?:GAINED|DEBT CHANGED) (.*?)(?=, (?:GAINED|DEBT CHANGED|reached) |$)',l.rstrip()) for x in m.split()]   # each list is space separated
    if not s: sys.exit('cannot read: '+l[:200])
    if any((l.split()[0],x) not in B for x in s): bad=1; print('NOT BOOKED',l[:200])
    else: print('booked (PK_DEBT.tsv or harmless copy)',l.split()[0],s[0])
sys.exit(bad)
