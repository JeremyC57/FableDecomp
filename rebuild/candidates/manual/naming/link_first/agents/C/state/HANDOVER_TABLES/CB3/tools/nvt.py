# nvt.py ROWFILE: the rows' sources (and tests) of $W into $L/nvt, to apply edits there
import os,sys,shutil; sys.path.insert(0,os.environ['N']); import census_pairs as CP
W=os.environ['W']; T=os.environ['L']+'/nvt/'; ent=CP.catalog(W)
for a in open(sys.argv[1]).read().split():
    for p in('rebuild/src/compiled/'+ent[a]['Source'],'rebuild/tests/'+ent[a]['TestSource']):
        if os.path.exists(W+'/'+p): os.makedirs(os.path.dirname(T+p),exist_ok=True); shutil.copy(W+'/'+p,T+p)
