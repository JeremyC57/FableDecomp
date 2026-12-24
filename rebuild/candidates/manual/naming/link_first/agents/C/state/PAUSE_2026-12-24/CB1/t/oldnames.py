# oldnames.py KITDIR: comments and tests of the kit's rows that still name an old spelling (Class::member or the bare stand-in word)
from lib import *
import csv
K=sys.argv[1]; H=list(csv.DictReader(open(K+'/HAND.tsv'),delimiter='\t')); seen=set()
for r in H:
    a=r['owner']; d=undname(r['old']); n=undname(r['new'])
    q=lambda s:(re.search(r"([\w<>, *:]*?)(~?[\w']+)\(",s.replace('`','')) or [None,'',''])
    m=re.search(r'(\w+)(?:<[^()]*>)?::(~?\w+)\(',d); pats=[]
    if m: pats.append(m[1]+'::'+m[2])
    else:
        m=re.search(r'(\w+)\(',d); 
        if m: pats.append(m[1])
    for p in (src(a),tst(a)):
        for i,l in enumerate(open(W+'/'+p,errors='replace').read().split('\n')):
            for x in pats:
                if x in n: continue
                if re.search(r'(?<![\w:])'+re.escape(x)+r'(?!\w)',l) and (p,i) not in seen: seen.add((p,i)); print(a,'src' if '/src/' in p else 'test',i+1,x,'|',l.strip()[:230])
