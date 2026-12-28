"""faults.py: from tc/*.ready (try_all.sh): rows that need no hand by the inputs but fail. tc/FAULTS.tsv (class, row, kit, later kit that edits the file too, N addresses with edits in the file, what)"""
from conf import *
N=C.defaultdict(set);SX=index()[0];O=[('class','row','kit','later kit','edits of','what')]
for a,d in naming().items():
    for e in d['edits']:N[e['f']].add(a)
for p in sorted(glob.glob(ORD+'tc/*.ready')):
    k=os.path.basename(p)[:-6]
    for l in open(p,errors='replace'):
        m=re.match(r'(?:\((\S+) edits this file too\) )?([0-9a-f]{8}) (.*)',l)
        if not m:continue
        x=m[3];w=re.search(r'wrong used (\d+) \(today (\d+)\)',x)
        c=('does not compile' if x.startswith('NO OBJECT') else 'other bytes' if x.startswith('DIFFERENT') else 'own name not in the object' if x.startswith('OWN') else None if x.startswith('not judged')
           else 'more wrong copies than today' if w and int(w[1])>int(w[2]) else 'calls a wrong name' if re.search(r' is \S+, not | called ',x) else None)
        if c:O.append((c,m[2],k,m[1] or '-',' '.join(sorted(N[SX.get(m[2])])),re.sub(r'^.*?unused \d*\s*','',x) if c!='other bytes' else x[:60]))
O[1:]=sorted(O[1:]);tsv(ORD+'tc/FAULTS.tsv',O);print(len(O)-1,'rows:',dict(C.Counter(r[0] for r in O[1:])),'; of them with a later kit on the same file',sum(r[3]!='-' for r in O[1:]))
