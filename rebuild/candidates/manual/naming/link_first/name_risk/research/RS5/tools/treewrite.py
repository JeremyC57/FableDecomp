"""write ready row files rows/<addr>.cpp for the tree family; treewrite.py [compile N seed]"""
import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
from treerows import *
import random
E=W+'/rebuild/include/engine'
have={f for f in os.listdir(E) if f.endswith('.h')}
idx=collections.defaultdict(list)
for f in sorted(have):
    for m in re.finditer(r'^\s*(?:class|struct|enum)\s+(\w+)\s*(?::[^;{]*)?\{',open(E+'/'+f,errors='replace').read(),re.M): idx[m.group(1)].append(f)
def head(parts):
    out=[p for p in parts[::-1] if isinstance(p,str)]
    ns=[p for p in out[:-1] if re.match(r'N[A-Z]',p)]; rest=[p for p in out if p not in ns]
    o=rest[0]
    for c in ([n+'_'+o+'.h' for n in ns]+[o+'.h']):
        if c in have: return c
    fs=idx.get(o,[])
    fs=[f for f in fs if not re.search(r'pass|local|inline|body',f)] or fs
    return min(fs,key=len) if fs else None
def make():
    out={}
    for a,(n,t,need,ev,e,c) in targets().items():
        if not n or not t or a in HOT or who(a).startswith('B:'): continue
        inc=[];bad=[];str_=False
        for kw,parts in sorted(need,key=str):
            if parts[-1]=='std': continue
            p=parts[-1] if isinstance(parts[-1],str) else parts[-1][1]
            if p in('CCharString','CWideString') : str_=True; continue
            h=head(tuple(x if isinstance(x,str) else x[1] for x in parts)); 
            if h: inc.append(h)
            else: bad.append(P.nm(parts))
        old=selfn[a]; is_set=n.startswith('??1?$set@')
        if is_set:
            q=re.match(r'template (.*)::~set\(\);',t).group(1); t='void DestroyOne(%s* container) { container->%s::~set(); }   // emits the implicit destructor as its own COMDAT'%(q,q)
        L_=['// '+dem([n])[n].replace('public: ',''),'// Leaf: '+n,'// Retail: Fable.exe (TLC, VC7.1) @ 0x'+a.upper(),
            '// Name: '+ev+'.','//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x%s + pair order. Was %s.'%(e.upper(),old),
            '// The body is stlport/fable_map.h\'s; _M_erase stays declared only, 0x%s has its own row.'%e.upper()]
        L_+=['#define FABLE_RETAIL_CCHARSTRING','#define FABLE_RETAIL_STLP_MAP','#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY']
        if n.startswith('??1?$map@'): L_.append('#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR')
        if n.startswith('?clear@?$set@'): L_+=['#define FABLE_RETAIL_STLP_SET','#define FABLE_RETAIL_STLP_TREE_ERASE','#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE']
        L_+=['#include "fable_compiler.h"']+(['#include "fable_string.h"'] if str_ else [])
        L_+=['#include "engine/%s"'%h for h in dict.fromkeys(inc)]+['#include "stlport/fable_containers.h"','#include "stlport/fable_map.h"','',t,'']
        out[a]=('\n'.join(L_),n,bad)
    return out
if __name__=='__main__':
    O=make(); os.makedirs(ME+'/rows',exist_ok=True)
    for a,(t,n,bad) in O.items(): open(ME+'/rows/%s.cpp'%a,'w').write(t)
    print(len(O),'files; type without header:',{a:b for a,(t,n,b) in O.items() if b})
    if ARG[:1]==['compile']:
        import ccrow,copies,subprocess
        ks=ARG[1:]
        for a in ks:
            try: o,err=ccrow.compile(a,O[a][0],'tree')
            except subprocess.TimeoutExpired: print(a,'timeout'); continue
            if not o: print(a,'FAILED',[x[-160:] for x in err][:2]); continue
            copies._o['p']=o; print(a,copies.cmp('p',O[a][1],int(a,16)),[s[0][:60] for s in o.syms.values() if s[1]>0 and s[3]==2 and s[4] and s[0]!=O[a][1]][:4])
