"""thinof.py REV ROWFILE...: rows at REV whose source includes (Option S, also through another row) the source of a row of ROWFILE and that are not in ROWFILE"""
import sys,subprocess,re,collections
r=subprocess.run(['git','grep','-n','-E',r'#include "\.\./src/compiled/',sys.argv[1],'--','rebuild/src/compiled'],capture_output=True,text=True).stdout
P=collections.defaultdict(set)
for l in r.splitlines():
    f=l.split(':')[1]; m=re.search(r'_([0-9a-f]{8})\.cpp"',l)
    if m: P[m[1]].add(f[-12:-4])
for F in sys.argv[2:]:
    R=set(open(F).read().split()); q=list(R); S=set()
    while q:
        for c in P.get(q.pop(),()):
            if c not in S: S.add(c); q.append(c)
    print(F.split('/')[-1],'extra:',' '.join(sorted(S-R)) or '-')
