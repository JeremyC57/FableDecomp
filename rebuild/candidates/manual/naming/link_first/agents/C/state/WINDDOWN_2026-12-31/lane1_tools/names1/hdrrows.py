"""hdrrows.py KITINPUT OUT : addresses of all landed rows whose source OR test reaches a header of the kit (text graph) -> OUT"""
import sys
K,OUT=sys.argv[1:3]
sys.argv=['readers.py']+[l.split('\t')[1].strip().replace('rebuild/include/','') for l in open(K+'/HDRPATH.tsv')]
exec(open('readers.py').read())
ad=lambda p:(re.findall(r'_([0-9a-f]{8})(?:_test)?\.cpp$',p) or [None])[0]
SS=set()
for h in sys.argv[1:]:
    s={h}; t=[h]
    while t:
        for x in g[t.pop()]:
            if x not in s: s.add(x); t.append(x)
    SS|=s
s2a={'rebuild/tests/'+v['TestSource']:a for a,v in ent.items() if v.get('TestSource')}; a2={'rebuild/src/compiled/'+v['Source']:a for a,v in ent.items()}
A={a2.get(p[len(W):],ad(p)) for p in allr}; T=set()
for p in glob.glob(W+'rebuild/tests/*/*/*.cpp'):
    if {os.path.normpath(q) for q in inc.findall(open(p,encoding='latin1').read())}&SS: T.add(s2a.get(p[len(W):],ad(p)))
print('rows by source',len(A),'by test only',len(T-A),'without address',None in A|T); open(OUT,'w').write('\n'.join(sorted(x for x in A|T if x))+'\n')
