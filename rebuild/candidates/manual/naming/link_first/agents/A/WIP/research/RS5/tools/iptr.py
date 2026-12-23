"""iptr.py list | try N | make: the pointer classes a row models itself get the name that retail's type information gives their table"""
from ccrow import *
import tabs,class_edit,random
RT={}
for a,ns in tabs.A.items():
    for n in ns:
        m=re.match(r'\?\?_7\?\$CIntelligentPointer@(\$\$CB)?V(\w+)@@@@6B@$',n)
        if m: RT['%08x'%a]=(n,'CIntelligentPointer<%s%s>'%('const ' if m.group(1) else '',m.group(2)))
def plan():
    P=collections.defaultdict(lambda:collections.defaultdict(set))
    for l in open(ME+'/work/CENSUS.tsv'):
        q=l.rstrip('\n').split('\t')
        if q[4] in RT and q[0].startswith('??_7') and q[0]!=RT[q[4]][0]: P[q[1]][q[0]].add(q[4])
    return P
def make(a,d):
    t=open(src[a],encoding='utf-8').read()
    for x,vs in sorted(d.items(),key=lambda z:(z[0]!='??_7CIntelligentPointer@@6B@',z[0])):
        if len(vs)!=1: raise class_edit.No('%s stands for %d tables'%(x,len(vs)))
        m=re.match(r'\?\?_7(\w+)@@6B@$',x)
        if not m: raise class_edit.No('table name '+x)
        t=class_edit.edit(t,m.group(1),RT[next(iter(vs))][1])
    f='template<class T> class CIntelligentPointer;\n'        # one declaration of the template, in front of its first instance
    t=t.replace(f,''); k=t.find('template<> class CIntelligentPointer<')
    if k>=0 and 'engine/CIntelligentPointer.h' not in t[:k]: t=t[:k]+f+t[k:]
    return t
def check(a,d,tag='iptr'):
    try: t=make(a,d)
    except class_edit.No as e: return 'hand',str(e),{}
    o,e=compile(a,t,tag)
    if not o: return 'hand','does not compile: '+' | '.join(e),{}
    ok,m,why=compare(obj(a),o)
    if not ok: return 'hand',why,{}
    miss=[RT[next(iter(v))][0] for x,v in d.items() if RT[next(iter(v))][0] not in m.values()]
    return ('auto' if not miss else 'hand'),'missing '+str(miss) if miss else '',m
if __name__=='__main__':
    P=plan()
    if sys.argv[1]=='list':
        print(len(P),'rows',collections.Counter(who(a).split(':')[0] for a in P)); c=collections.Counter(x for d in P.values() for x in d); print(c.most_common(60))
        c=collections.Counter()
        for a,d in P.items():
            try: make(a,d); c['made']+=1
            except class_edit.No as e: c[re.sub(r'\d+ def.*','n definitions',str(e))[:60]]+=1
            except KeyError: c['no source (fat/thin)']+=1
        print(c.most_common(30))
    if sys.argv[1]=='rows':
        for a in sys.argv[2:]:
            r=check(a,P[a]); print(a,dict(P[a]),r[0],r[1],len(r[2])); print('\n'.join('    %s -> %s'%kv for kv in r[2].items()))
    if sys.argv[1]=='try':
        random.seed(int(sys.argv[3]) if len(sys.argv)>3 else 5)
        for a in random.sample(sorted(P),int(sys.argv[2])):
            r=check(a,P[a]); print(a,dict(P[a]),r[0],r[1],len(r[2]))
