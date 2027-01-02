# the strong double functions of ALLDUP.tsv: which of the copies differ from Fable.exe, which are in rows whose own function it is
import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
OB={}
def ob(a):
    if a not in OB: OB[a]=Ob(S+'/lanes/LK2/lp5/obj/%s.obj'%a)
    return OB[a]
c=collections.Counter(); out=[]
for l in open('w/J/ALLDUP.tsv',encoding='latin1'):
    g,sec,n,A=l.rstrip('\n').split('\t'); A=A.split()
    if sec!='.text': c['not code']+=1; continue
    f=ah(g); H=sorted(T.get(f,())); st={}
    for a in A:
        if a in H: st[a]='home'; continue
        try: R=[compare(ob(a),f,h)[0] for h in H]
        except KeyError: R=['?']
        st[a]='no home' if not H else 'equal' if 'equal' in R else R[0]
    k='no home' if not H else 'a copy differs' if 'differs' in st.values() else 'unknown target' if 'unknown' in st.values() else 'all equal'
    k2='home among them' if any(a in H for a in A) else 'home elsewhere or not landed'
    c[k,k2]+=1; out.append('\t'.join((g,' '.join(H),k,k2,' '.join('%s=%s'%x for x in sorted(st.items())))))
    if len(OB)>400: OB.clear()
open('w/J/DUPJ.tsv','w').write('\n'.join(out)+'\n')
for k,n in c.most_common(): print(n,k)
