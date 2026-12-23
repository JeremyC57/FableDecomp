"""copies6.py: for every used name that some object defines itself: does the copy equal the landed row -> COPIES_OF_ALIASES.tsv
 equal = same bytes (relocated fields left out) and every relocation goes to the same name, or to a pair of names of ALIASES.tsv; jump = the copy only jumps to the row"""
import json,collections,sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *; import clproof as C
def main(break_=False):
    db=json.load(open(ME+'/work/db.json')); sd=json.load(open(ME+'/work/side.json')); na={r[0]:r for r in tsv(LK+'/out4/alias/names_alias.tsv')}
    df={r[0]:r for r in tsv(LK+'/out4/alias/defined.tsv')}
    par={}
    for r in tsv(LK+'/lp4/rows.tsv'): par[r[0]]=(r[4].split(',')[0] if r[1]=='thin' and r[4] else r[0])
    al={}
    for o in db: al[C.nh(o['x'])]=C.nh(o['row'])
    m=lambda n:al.get(n.split('+')[0],n.split('+')[0])+n[len(n.split('+')[0]):]
    memo={}
    def F(o):
        if o not in memo:
            p=LK+'/lp4/obj/%s.obj'%o; memo[o]=C.funcs(p)[0] if os.path.exists(p) else {}
            if len(memo)>400: memo.pop(next(iter(memo)))
        return memo[o]
    out=[]; c=collections.Counter()
    for o,x in zip(db,sd):
        cls=na.get(o['x'],['']*9)[1]
        if not o['defs'] and cls!='defined' and o['x'] not in df: continue
        if not o['defs']: out.append((o['x'],o['row'],o['a'],0,0,'defined in no compiled object of a row (a vendor or left out object)','')); c['none']+=1; continue
        var={}
        for u,v in o['defs'].items(): var.setdefault(v[1]+v[2],[]).append(u)
        h=F(par.get(o['a'],o['a'])).get(C.nh(o['row'])); res=[]
        if h and break_: h=(h[0][:-1]+b'\x99',h[1],h[2])
        for k,us in sorted(var.items(),key=lambda t:-len(t[1])):
            f=F(us[0]).get(C.nh(o['x']))
            if f is None: res.append(('data or not found',len(us),us[0])); continue
            tgt=[m(n) for _,_,n in f[1]]
            if h is None: r='row has no object'
            elif f[0].rstrip(b'\xcc')==h[0].rstrip(b'\xcc') and [(q[0],m(q[2])) for q in f[1]]==[(q[0],m(q[2])) for q in h[1]]: r='equal'
            elif f[0].rstrip(b'\xcc')==h[0].rstrip(b'\xcc'): r='same bytes, other call targets'
            elif len(f[0])==5 and f[0][:1]==b'\xe9' and tgt==[C.nh(o['row'])]: r='jump to the row'
            else: r='different'
            res.append((r,len(us),us[0]))
        kinds={r[0] for r in res}; v='equal' if kinds=={'equal'} else 'jump to the row' if kinds<={'equal','jump to the row'} else 'different' if 'different' in kinds else sorted(kinds)[0]
        usedcopy=sorted(u for u in o['defs'] if o['refs'].get(u)); 
        out.append((o['x'],o['row'],o['a'],len(o['defs']),len(o['need']),v,'; '.join('%s: %d objects, e.g. %s'%r for r in res)[:300])); c[(v,'used' if o['need'] else 'unused')]+=1
    return out,c
if __name__=='__main__':
    if '--break' in sys.argv:
        a,b=main()[1],main(True)[1]; print('as is',a.most_common(6)); print('one byte of every row changed',b.most_common(6)); sys.exit(0 if not b[('equal','used')] else 1)
    out,c=main()
    rk={'different':0,'same bytes, other call targets':1,'data or not found':2,'row has no object':2,'equal':3,'jump to the row':3}
    out.sort(key=lambda r:(rk.get(r[5],4),-(r[4]>0),-r[4]))
    open(ME+'/COPIES_OF_ALIASES.tsv','w').write('name_used\tname_of_the_landed_row\trow\tobjects_that_define_it\tobjects_that_use_it\tcopy_against_row\tvariants\n'+''.join('\t'.join(map(str,r))+'\n' for r in out)); print(len(out),c.most_common())
