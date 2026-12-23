"""callees.py: every address field of the row's own function in every ready patch/file: the symbol must be the name of the retail address (self name now, or the new name of this list)"""
import sys; sys.argv=['x']
from db import *
import pickle,copies,json
from copies import pe
E,fb,CD,SC,VS,RN=pickle.load(open(ME+'/work/edits.pkl','rb'))
IS=json.load(open(ME+'/work/iptr_self.json'))
nm=lambda t: bl(RN.get(t,selfn.get(t,'')))
NOW=lambda t: bl(selfn.get(t,''))
CEN=collections.defaultdict(set)      # spellings already used for an address by the landed objects
for l in open(ME+'/work/CENSUS.tsv'):
    q=l.rstrip('\n').split('\t'); CEN[q[4]].add(bl(q[0]))
used=collections.defaultdict(set)     # spelling -> addresses
for t,s in CEN.items():
    for n in s: used[n].add(t)
def objfile(e):
    p=e[9]; a=e[5]
    if p.startswith('patches/'): return ME+'/work/cc/final/%s.obj'%a
    if p.startswith('thin/'): return ME+'/work/cc/thin/%s.obj'%a
    for t in('tree','rows','treeprove'):
        if os.path.exists(ME+'/work/cc/%s/%s.obj'%(t,a)): return ME+'/work/cc/%s/%s.obj'%(t,a)
def run(fake=None):
    out=[]; n=0; noobj=[]
    for e in E:
        if not e[9]: continue
        a=e[5]; p=objfile(e)
        if not p or not os.path.exists(p): noobj.append(a); continue
        o=L.Obj(open(p,'rb').read()); self_=IS.get(a) or (e[4] if not e[9].endswith(('iptr.diff','dtor.diff','visit.diff','lists.diff')) else selfn[a])
        f=copies.func(o,self_)
        if not f: noobj.append(a+':'+self_[:40]); continue
        sec,off,end,_=f; d=o.data(sec); va=int(a,16)
        lo=copies.obj(a); landed={bl(s) for _,s,_ in copies.relocs(lo,selfn[a])} if lo else set()
        for ra,si,rt in o.relocs(sec):
            if not off<=ra<end or rt not in(6,0x14): continue
            s=o.syms[si][0]
            if s.startswith(('$','__ehhandler','__except_list','.','__real','__imp')) or s.startswith('??_C@'): continue
            hold=int.from_bytes(pe.read(va+ra-off,4),'little'); add=int.from_bytes(d[ra:ra+4],'little')
            t='%08x'%((hold+va+ra-off+4-add if rt==0x14 else hold-add)&0xffffffff); n+=1
            if fake and s==fake[0]: s=fake[1]; 
            b=bl(s)
            if b in landed and not fake: continue      # the landed row says it already: not brought in by the patch
            if t in selfn:
                if b!=nm(t):
                    out.append((a,e[0],e[9],s,t,RN.get(t,selfn[t]),'old name of a row this list renames' if b==NOW(t) else 'same as landed uses' if b in CEN[t] else 'NEW spelling'))
            else:
                if b in rowsof: out.append((a,e[0],e[9],s,t,'(no row)','name of another row'))
                elif any(x!=t for x in used.get(b,())): out.append((a,e[0],e[9],s,t,'(data/table)','name used at '+' '.join(sorted(used[b]-{t})[:4])))
    return n,out,noobj
if __name__=='__main__':
    n,out,no=run(); print('address fields',n,'mismatches',len(out),'no object',len(no),no[:8])
    print(collections.Counter((o[1],o[6].split(' at ')[0]) for o in out))
    pickle.dump(out,open(ME+'/work/callees.pkl','wb'))
    for o in out:
        if o[6].startswith(('NEW','name')): print(o[0],o[1],o[3][:80],'|',o[4],o[5][:80],'|',o[6][:60])
