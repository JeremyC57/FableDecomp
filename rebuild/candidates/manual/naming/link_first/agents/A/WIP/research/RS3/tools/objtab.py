"""(table, object) -> [slot symbol] as the object has it (weak ??_E resolved to ??_G). Cached."""
from common import *
_p=ME+'objtab.pkl'
def read(o,want=None):
    ob=L.Obj(open(objpath(o),'rb').read()); out={}
    for nm,sec,val,scl,_ in list(ob.syms.values()):
        if sec<=0 or scl!=2 or not nm.startswith('??_7'): continue
        rel={r[0]:r for r in ob.relocs(sec)}
        ends=[s[2] for s in ob.syms.values() if s[1]==sec and s[2]>val]
        n=(min(ends+[len(ob.data(sec))])-val)//4
        out[nm]=[ob.syms[rel[val+4*k][1]][0] if val+4*k in rel else '' for k in range(n)]
    return out
if __name__=='__main__':
    objs=sorted({c['object'] for c in R(O+'vft/vft_copies.tsv')}); D={}
    for i,o in enumerate(objs):
        for n,s in read(o).items(): D[(n,o)]=s
    pickle.dump(D,open(_p,'wb')); print(len(objs),len(D))
else: OT=pickle.load(open(_p,'rb')) if os.path.exists(_p) else {}
