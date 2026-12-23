"""proof.py: PROVEN.tsv bookkeeping. check(a, object, selfname): the row's own function against retail, address fields masked, call targets by name"""
import copies, pickle, os
from copies import *
PP=ME+'/work/proven.pkl'
P=pickle.load(open(PP,'rb')) if os.path.exists(PP) else {}
def check(a,o,name=None):
    name=name or selfn[a]; copies._o['new']=o; v=copies.cmp('new',name,int(a,16))[0]
    if v.startswith('callee:'):
        # call targets by name: a target this list renames counts under its new name
        bad=[]
        for w in v[7:].split(';'):
            n,_,t=w.rpartition('->')
            if NEW.get(t)!=bl(n): bad.append(w)
        v='equal' if not bad else 'callee:'+';'.join(bad)
    return v
NEW={}
def note(group,a,kind,compiled,own,other,patch):
    P[(group,a)]=(kind,compiled,own,other,patch)
def save(): pickle.dump(P,open(PP,'wb'))
