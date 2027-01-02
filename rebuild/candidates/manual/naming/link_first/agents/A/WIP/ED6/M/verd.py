"""verd.py : old verdicts by home and form of the copy -> w/M/VERD.pkl  {(home,form): [(class, source)]}. class: shown, not shown, different
Emulator lists carry the form themselves (sieve.py). Judged lists carry only home and row: the form is read from the object that was judged (used/obj of 1 January, else 29 December), and only when it holds exactly one differing copy of the home"""
import sys,pickle; sys.argv=['x']; exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ","")); import glob
V=collections.defaultdict(list); J=S+'/keep/ED6/J/used/'
for f in sorted(glob.glob('w/J/EMU*.[012]')+[J+'EMU_B.tsv',S+'/keep/ED7/used/EMU.tsv']):
    for l in open(f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[2]) and q[3] in('same+','same?','differs','undecided','error'): V[q[0],q[2]].append(({'same+':'shown','differs':'different'}.get(q[3],'not shown'),'emulator '+q[3]))
c=collections.Counter(); OC={}
def forms(h,a):
    for d in (L7+'w/used/obj/',S+'/lanes/LK2/lp5/obj/'):
        p=d+up.get(a,a)+'.obj'
        if os.path.exists(p):
            if p not in OC: OC[p]=Obj(p)
            o=OC[p]; F=[form(o,n) for n in o.fn if h in homes(n) and compare(o,n,h)[0]!='equal']; 
            if F: return F
    return []
K={'C':'shown','A':'different','N':'different'}; seen=set()
for f in (J+'JUDGED.tsv',J+'HAND.tsv'):
    for l in open(f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='home' or q[2] not in K: continue
        if q[1]=='*': V[q[0],'*'].append((K[q[2]],'read: '+q[3][:160])); c['all copies of a home']+=1; continue
        F=set(forms(q[0],q[1])); c['form read' if len(F)==1 else 'no form' if not F else 'several']+=1
        for x in F:
            if len(F)==1: V[q[0],x].append((K[q[2]],' '.join(q[3:5])[:200]))
pickle.dump(dict(V),open('w/M/VERD.pkl','wb')) if 'pickle' in globals() else None
print(len(V),'forms with a verdict;',dict(c),collections.Counter(x for L in V.values() for x in {y[0] for y in L})); print('forms with two different verdicts',sum(len({y[0] for y in L})>1 for L in V.values()))
