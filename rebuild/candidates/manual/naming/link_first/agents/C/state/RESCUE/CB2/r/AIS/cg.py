# cg.py: default constructor of each class: written or compiler-generated in both PDBs, access; and what the landed row is
import json,re,sys
sys.argv=['x']; S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/r/AIS/'; sys.path.insert(0,L)
import importlib.util,collections
def mod(p):
    s=open(L+'need.py').read().replace('FableWin.tpi',p+'.tpi').split("if __name__")[0]; g={}; exec(s,g); return g
G={p:mod(p) for p in ('FableWin','Ego_r')}
J=json.load(open(L+'need.json')); out={}
for c in list(J)+['CAIStateGroup_WorkBase<CAIStateGroupBase>']:
    r=[]
    for p in G:
        g=G[p]
        if c not in g['cls']: r.append('norec'); continue
        n=c.split('<')[0]
        ms=[m for m in g['meth'](c)[1] if m[0]==n]; r.append(' '.join('cg' if m[3] else 'written'+'?PO*'[m[1]] for m in ms) or 'none')
    out[c]=r
json.dump(out,open(L+'cg.json','w'),indent=0)
print(collections.Counter(map(tuple,out.values())).most_common())
