"""rec2.py CLASS...: constructors, destructor and assignment of a class in the records of Ego_r.pdb and FableWin.pdb: type number of the class, and 'made' (compiler-generated) or 'written' per function"""
import os,sys
S=os.environ['S']; os.environ.setdefault('LT',S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools'); sys.path.insert(0,S+'/lanes/CB3/nv/pt'); import pdbtypes
for p in ('Ego_r','FableWin'):
    P=pdbtypes.T(S+'/pdb/debug tlc/%s.pdb'%p)
    for c in sys.argv[1:]:
        r=P.cls(c)
        if not r: print(p,c,'no record'); continue
        print(p,'0x%X'%P.p.full[c],c,'; '.join(m['text']+(' made' if m['artificial'] else ' written') for m in r[1] if m['name'].split('<')[0] in (c.split('::')[-1],'~'+c.split('::')[-1],'operator=')))
