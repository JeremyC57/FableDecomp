import sys; sys.argv=sys.argv[:1]
import pickle
from decide2 import DEC,O_
from shared_auto import R as SR
from db import *
TR=pickle.load(open(ME+'/work/proven_tree.pkl','rb')); PV=pickle.load(open(ME+'/work/proven.pkl','rb'))
SH=[]
for l in open(ME+'/SHARED.tsv').read().split('\n')[1:]:
    if l: q=l.split('\t'); SH.append((q[0],q[1],q[3].split()))
import treerows
TT=treerows.targets()
def leaf_after(a):
    p=ME+'/patches/%s.shared.diff'%a
    if os.path.exists(p):
        for l in open(p,encoding='utf-8',errors='surrogateescape'):
            m=re.match(r'\+// Leaf: (\S+)',l)
            if m: return m.group(1)
    return None
def state(a,nm):
    """(class, new name, evidence)"""
    if a in HOT: return 'HOT','',''
    if a in O_: return 'open','',O_[a]
    if a in DEC:
        k,p,n,ev=DEC[a]
        if k=='keep': return 'keep',nm,ev
        pr=PV.get(('SH2',a))
        if pr and pr[2]=='equal': return 'patch',(leaf_after(a) or n or ''),ev
        return 'hand',n or '',ev
    if a in TR: return ('rows' if TR[a][0]=='equal' or TR[a][0].startswith('callee') else 'hand'),TT[a][0],TT[a][3]
    for g in ('D1','DD','DDgen'):
        if (g,a) in PV and PV[(g,a)][2]=='equal': return 'patch',leaf_after(a) or (SR[a][0] if a in SR else ''),PV[(g,a)][0]
    if a in SR: return 'R:'+SR[a][2],SR[a][0],SR[a][1]
    return 'none','',''
if __name__=='__main__':
    c=collections.Counter(); L=collections.defaultdict(list)
    for nm,k,rs in SH:
        for a in rs:
            s=state(a,nm); c[s[0],bool(s[1]) , 'B' if who(a).startswith('B') else '']+=1; L[s[0]].append((a,who(a),nm[:60],s[1][:90]))
    for k,v in sorted(c.items(),key=str): print(k,v)
    for k in ('none',): print(len(L[k])); [print(*x) for x in L[k]]
    for k in L:
        if k.startswith('R:'): print('##',k,len(L[k])); [print('  ',*x) for x in L[k][:70]]
