from base import *
from decls import nameof
an=tsv(ME+'/data/an1.tsv'); lo,hi=int(sys.argv[1]),int(sys.argv[2])
for x in an[lo:hi]:
    if NS.is_std(x['U']) or x['addr'] in('00a01b50','00a01c10','00a01b90','00a01b10'): continue
    n,c=nameof(x['U']); tok={'ctor':c,'dtor':'~'+c,'sdd':'~'+c}.get(n,n)
    print('##',x['addr'][2:],'P' if x['pl']!='.' else '-','|',x['U'][:110])
    for u in x['users'].split(',')[:3]:
        L=[l.strip() for l in text(u).split('\n') if re.search(r'(?<![\w])'+re.escape(tok)+r'\s*\(',l) and not l.strip().startswith('//')]
        print('  ',u,'!' if claim(u) else '',' ;; '.join(l[:130] for l in L[:4]))
