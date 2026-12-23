"""trial.py CAUSE [N|all] : apply the edit of one cause (tools/causes.py) to the rows that carry its copies, compile, and compare.
A row PASSES when its own function keeps bytes and names, and every copy of the cause then equals the landed home (or is gone).
Log ../tmp/trial_<cause>.tsv: row, result, own, copies fixed / still different / gone, functions changed beside the targets, message."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
from collections import Counter,defaultdict
import causes
T=[l.rstrip('\n').split('\t') for l in open(ME+'/tmp/copies.tsv')]
HOME={t[0]:t[1] for t in T}; _h={}
def homef(m):
    if m not in _h: _h[m]=funcs(opath(HOME[m])).get(m)
    return _h[m]
def own(a,f,g):
    l=leaf_of(a,f)
    if not l: return None,'?'
    if l not in g: return l,'GONE'
    return l,verdict(f[l],g[l])
def run(name,rowset=None,limit=None,tag=None,quiet=False):
    c=causes.C[name]; per=defaultdict(set)
    for t in T:
        if c['sel'](t): per[t[2]].add(t[0])
    A=[a for a in sorted(per) if rowset is None or a in rowset]
    if limit and limit<len(A):
        step=len(A)/limit; A=[A[int(i*step)] for i in range(limit)]
    v=tag or name; g=open(f'{ME}/tmp/trial_{v}.tsv','w'); K=Counter(); cc=Counter()
    for a in A:
        s=source(a); n=c['edit'](a,s,per[a]) if c.get('edit') else s
        if n is None: K['NO_EDIT']+=1; cc['no edit']+=len(per[a]); g.write(f'{a}\tNO_EDIT\t\t{len(per[a])}\n'); continue
        r=build(a,'t_'+v,src=n,overlay=c.get('overlay'),force=True,addflags=c.get('flags',()))
        if r: K['COMPILE_FAIL']+=1; cc['compile fail']+=len(per[a]); g.write('%s\tCOMPILE_FAIL\t\t%d\t%s\n'%(a,len(per[a]),' '.join(r.split())[-260:])); continue
        f,q=funcs(opath(a)),funcs(opath(a,'t_'+v)); l,o=own(a,f,q); st=Counter(); 
        for m in per[a]: st['gone' if m not in q else 'fixed' if verdict(q[m],homef(m))=='EQ' else 'still']+=1
        side=[('+' if m not in f else '-' if m not in q else '~')+m for m in sorted(set(f)|set(q)) if m not in per[a] and m!=l and not(m in f and m in q and verdict(f[m],q[m])=='EQ')]
        worse=[m for m in side if m[0]!='-' and m[1:] in HOME and verdict(q[m[1:]],homef(m[1:]))!='EQ' and not(m[0]=='~' and verdict(f[m[1:]],homef(m[1:]))!='EQ')]
        good=[m for m in side if m[1:] in HOME and m[0]=='~' and verdict(q[m[1:]],homef(m[1:]))=='EQ']
        if o=='?': o='EQ?' if not [m for m in side if m[0]!='-'] else '?'
        res='PASS' if o in('EQ','EQ?') and not st['still'] and not worse else 'OWN_CHANGED' if o not in('EQ','EQ?') else 'STILL' if st['still'] else 'WORSE'
        K[res]+=1; cc[res]+=len(per[a]); g.write('\t'.join([a,res,o,'fixed %d still %d gone %d'%(st['fixed'],st['still'],st['gone']),'also good '+' '.join(good),'worse '+' '.join(worse),'side '+' '.join(side)])+'\n')
    print(v,'rows',dict(K),'copies',dict(cc))
    return K
if __name__=='__main__':
    run(sys.argv[1],limit=None if len(sys.argv)<3 or sys.argv[2]=='all' else int(sys.argv[2]))
