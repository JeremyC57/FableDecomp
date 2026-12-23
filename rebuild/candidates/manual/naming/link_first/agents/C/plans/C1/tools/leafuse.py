"""leafuse.py: for each big script class: how the row's own function (and the rest of the object) uses the destructor whose copies differ. Rows by (copy forms in the object, leaf calls ~X?, leaf expands ~X?)."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
from collections import Counter,defaultdict
T=[l.rstrip('\n').split('\t') for l in open(ME+'/tmp/copies.tsv')]
X={'THING':('??1CScriptThing@@UAE@XZ','??_GCScriptThing@@UAEPAXI@Z','??_7CBaseX'),
'ALIVE':('??1CIsThingAlive@NScript@@UAE@XZ','??_GCIsThingAlive@NScript@@UAEPAXI@Z',''),
'CONSC':('??1CIsThingConscious@NScript@@UAE@XZ','??_GCIsThingConscious@NScript@@UAEPAXI@Z',''),
'MOVIE':('??1CScriptGameResourceObjectMovieBase@@UAE@XZ','??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z',''),
'STB':('??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ','??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z','')}
for n in sys.argv[1:] or X:
    d,g,_=X[n]; per=defaultdict(dict)
    for t in T:
        if t[0] in(d,g): per[t[2]][t[0]]=t
    K=Counter(); eg=defaultdict(list)
    for a,m in per.items():
        f=funcs(opath(a)); l=leaf_of(a,f); x=f[l]
        calls=sum(r[2]==d for r in x.rel); others=sum(r[2]==d for q in f for r in f[q].rel if q not in(l,g))
        k=('G%s'%(m[g][4] if g in m else ('ok' if g in f else '-')),'D%s'%(m[d][4] if d in m else ('ok' if d in f else 'undef' if calls or others or (g in f and any(r[2]==d for r in f[g].rel)) else '-')),'leaf calls' if calls else 'leaf not','others call' if others else '')
        K[k]+=1; eg[k].append(a)
    print('==',n,len(per)); 
    for k,c in K.most_common(): print('  ',c,k,' '.join(eg[k][:4]))
