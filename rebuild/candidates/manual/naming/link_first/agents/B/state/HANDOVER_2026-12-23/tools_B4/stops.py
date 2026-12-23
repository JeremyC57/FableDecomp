"""stops.py KIT LOG : 0 when every stopping line of the step-5 pre-check is a copy booked in the kit's PK_DEBT.tsv (gained, or a HEAD copy whose bytes changed; the gate itself accepts those)"""
import sys,os,re
K=os.environ['S']+'/codex_review/kits/'+sys.argv[1]; T=open(sys.argv[2]).read(); n=int(re.search(r', (\d+) stopping',T)[1]); p=K+'/PK_DEBT.tsv'
B={(q[0],q[1]) for q in (l.split('\t') for l in open(p))} if os.path.exists(p) else set(); ok=set()
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import harmok; HK=harmok.named(K); B|=HK
for l in T.split('\n'):
    m=re.match(r'(\w{8}) NEQ (?:gained: \w+\s+|debt changed: )(\S+)$',l)
    if m and (m[1],m[2]) in B: ok.add((m[1],m[2])); print('harmless copy, the gate checks it' if (m[1],m[2]) in HK else 'booked in PK_DEBT.tsv',m[1],m[2])
    elif m or ' STOP ' in l: print('STOPS',l[:200]); sys.exit(1)
sys.exit(0 if n in (len(ok),len({a for a,s in ok})) else 1)
