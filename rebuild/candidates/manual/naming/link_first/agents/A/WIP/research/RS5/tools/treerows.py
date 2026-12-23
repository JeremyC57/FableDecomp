"""treerows.py probe|write : ready row files for tree destructors and tree clears over the shared stlport/fable_map.h.
probe: all rows in one translation unit (nested types get a declaration of their outer class), each function compared with retail at its address."""
from treetypes import *
import cppname as P
KEYW={'V':'class','U':'struct','W4':'enum'}
def targets():
    """row -> (new name, instantiation text, needed types, evidence, erase address, tree name tuple)"""
    out={}; byerase=collections.defaultdict(list)
    for r in tsv(ME+'/SHARED.tsv'):
        if r[0].startswith('??1CRetailTree_erase') or 'CTCCarryable_OnKill' in r[0]:
            for a in r[3].split(): byerase[(calls(a)[0],'clear' if 'OnKill' in r[0] else 'dtor')].append(a)
    third={'004ae760':'??1CScriptConversationManager@@QAE@XZ','004ad960':'??1CBulletTimeManager@@QAE@XZ'}
    for (e,k),al in sorted(byerase.items()):
        c,ev=ttype(e); al=sorted(al)
        for i,a in enumerate(al):
            if a in third: out[a]=(third[a],None,set(),'third destructor of the tree: a class whose only member with a destructor is the map at +0',e,None); continue
            if c is None: out[a]=(None,None,set(),'erase %s has no type'%e,e,None); continue
            need=set()
            try: s=P.nm(c,need)
            except M.Bad: s=None
            if k=='dtor':
                # siblings already landed under a typed name count for the order
                sib=[x for x in rowsof.get(bl(M.dtor(c)),[]) if x not in al]
                if i==0 and not sib and not (len(al)==1 and M.dtor(c) in rowsof): new=M.dtor(c); txt='template %s::~_Rb_tree();'%s
                elif i<=1 or sib:
                    if '_Identity' not in str(c[0][2][2]) and c[0][2][1][2][0][0]!='t': out[a]=(None,None,set(),'the tree has stand-in types, the map over it has no value type',e,None); continue
                    m=M.assoc(c); q=P.nm(m,need) if s else None; new=M.dtor(m); txt='template %s::~%s();'%(q,m[0][1])
                    if [x for x in rowsof.get(bl(new),[]) if x!=a] : new=None
                else: new=None; txt=None
            else:
                new='?clear@'+M.Wr().name(c)+'QAEXXZ'; txt='template void %s::clear();'%s
                same=[x for x in rowsof.get(bl(new),[]) if x!=a]
                # two clears of one tree: the tree's own and the map's / set's; in 21 of 24 landed pairs the map's or set's lies lower
                if same or (len(al)==2 and i==0):
                    try:
                        m=M.assoc(c); q=P.nm(m,need) if s else None; new='?clear@'+M.Wr().name(m)+'QAEXXZ'; txt='template void %s::clear();'%q
                        ev+='; the other clear of this tree is '+(same or al[1:])[0]+' (map/set clear lies lower in 21 of 24 landed pairs)'
                    except (M.Bad,IndexError): new=None
                    if new and [x for x in rowsof.get(bl(new),[]) if x!=a]: new=None
            out[a]=(new,txt if s else None,need,ev,e,c)
    return out
def decls(need,probe):
    inc=set(); d=[]
    for kw,parts in sorted(need,key=str):
        if parts[-1]=='std' or not isinstance(parts[0],str): 
            if parts[-1]!='std' and not isinstance(parts[0],str): inc.add(parts[0][1])
            continue
        if any(not isinstance(p,str) for p in parts): d.append('#error template outer'); continue
        out=parts[::-1]; ns=[p for p in out[:-1] if re.match(r'N[A-Z]',p)]; cl=[p for p in out[:-1] if p not in ns]
        w=KEYW.get(kw[0] if kw[0]!='W' else 'W4','class')
        if out[-1] in('CCharString','CWideString'): inc.add('fable_string'); continue
        if cl and not probe: inc.add(cl[0]); continue
        body=w+' '+out[-1]+(' { %s_probe }'%out[-1] if w=='enum' else ' { public: long probe; }' if probe else '')+';'
        for p in reversed(cl): body=('struct ' if 0 else 'class ')+p+' { public: '+body+' };'
        for p in reversed(ns): body='namespace '+p+' { '+body+' }'
        d.append(body)
    return inc,d
if __name__=='__main__':
    T_=targets()
    for a,(n,t,need,ev,e,c) in sorted(T_.items()):
        if n is None: print('no name',a,selfn[a][:40],e,ev[:90])
    print(len(T_),sum(1 for x in T_.values() if x[0]),'with name', sum(1 for x in T_.values() if x[1] and x[0]),'with text')
    if sys.argv[1:]==['probe']:
        import ccrow, copies
        need=set(); txt=[]; seen=set()
        for a,(n,t,nd,ev,e,c) in sorted(T_.items()):
            if n and t and t not in seen: need|=nd; txt.append(t); seen.add(t)
        inc,d=decls(need,True)
        # one outer class declared once: merge
        merged=collections.OrderedDict()
        for x in d:
            m=re.match(r'(namespace \w+ \{ )?class (\w+) \{ public: (.*) \};( \})?$',x)
            if m: merged.setdefault((m.group(1) or '',m.group(2)),[]).append(m.group(3))
            else: merged[x]=None
        D=[]
        for k,v in merged.items(): D.append(k if v is None else k[0]+'class '+k[1]+' { public: '+' '.join(v)+' };'+(' }' if k[0] else ''))
        src_='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n#include "fable_compiler.h"\n#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "stlport/fable_map.h"\n'+'\n'.join('#include "engine/%s.h"'%i for i in sorted(inc) if i!='fable_string')+'\n'+'\n'.join(D)+'\n'+'\n'.join(txt)+'\n'
        o,err=ccrow.compile('004ac4e0',src_,'treeprobe'); print('compiled' if o else err)
        if o:
            copies._o['probe']=o; r=collections.Counter()
            for a,(n,t,nd,ev,e,c) in sorted(T_.items()):
                if n and t:
                    v=copies.cmp('probe',n,int(a,16)); r[v[0].split(':')[0].split('@')[0]]+=1
                    if v[0]!='equal': print(a,v[0][:150],n[:80])
            print(r)
