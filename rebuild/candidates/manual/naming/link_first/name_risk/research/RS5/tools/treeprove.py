"""for each tree row: try the preamble of a landed row of the same tree, then the built one; write rows/<a>.cpp and PROVEN lines"""
import sys; A=sys.argv[1:]; sys.argv=sys.argv[:1]
from treewrite import *
import ccrow,copies,pickle
PF=ME+'/work/proven_tree.pkl'
PR=pickle.load(open(PF,'rb')) if os.path.exists(PF) else {}
lead=re.compile(r'^\s*#\s*(define|include|undef|pragma|ifn?def|if|endif|else)\b')
def preamble(a,text):
    """leading preprocessor lines and one-line forward declarations of a landed row"""
    t=re.sub(r'(?s)/\*.*?\*/','',text); out=[]
    for l in t.split('\n'):
        l=re.sub(r'\s*//.*','',l)
        if not l.strip(): continue
        if lead.match(l) or re.match(r'^\s*(class|struct|enum)\s+\w+\s*;\s*$',l) or re.match(r'^namespace \w+ \{ (class|struct|enum) \w+; \}\s*$',l): out.append(l)
        else: break
    return out
def cands(a,text,n,e):
    cls=M.Wr().name(ttype(e)[0])
    body=text.split('\n'); k=max(i for i,l in enumerate(body) if l.startswith('#include')); 
    com=[l for l in body if l.startswith('//')]; tail='\n'.join(body[k+1:]); own=[l for l in body if l.startswith('#')]
    sib=[x for x,s in selfn.items() if cls[:-1] in s and x in src and x!=a]+[x for x in [e] if x in src]
    seen=set()
    for x in sib[:12]:
        p=preamble(x,open(src[x],errors='replace').read())
        if not any('fable_map.h' in l or 'STLP_MAP' in l for l in p): continue
        p=[l for l in p if not re.search(r'STLP_TREE_(ERASE_BODY|MERASE_NOINLINE)|optimize',l)]
        need=[d for d in own if d.startswith('#define') and d not in p]
        q=need+(['#include "fable_compiler.h"'] if not any('fable_compiler.h' in l for l in p) else [])+p+([] if any('fable_map.h' in l for l in p) else ['#include "stlport/fable_map.h"'])
        t='\n'.join(com+q)+'\n'+tail
        if '\n'.join(q) not in seen: seen.add('\n'.join(q)); yield 'preamble of the landed row '+x,t
    yield 'built',text
if __name__=='__main__':
    O=make(); T_=targets(); import time; t0=time.time()
    todo=[a for a in sorted(O) if a not in PR or PR[a][0]!='equal']
    if A: todo=[a for a in todo if a in A] if A[0]!='all' else todo
    for a in todo:
        if time.time()-t0>800: print('more to do'); break
        text,n,bad=O[a]; best=None
        for how,t in cands(a,text,n,T_[a][4]):
            o,err=ccrow.compile(a,t,'tree')
            if not o: best=best or ('not compiled',' '.join(err)[-200:],how,''); continue
            copies._o['p']=o; v=copies.cmp('p',n,int(a,16))
            other=[s[0] for s in o.syms.values() if s[1]>0 and s[3]==2 and s[4] and s[0]!=n]
            if v[0]=='equal' or best is None or best[0]=='not compiled': best=(v[0],'',how,';'.join(other)); 
            if v[0]=='equal': open(ME+'/rows/%s.cpp'%a,'w').write(t); break
        PR[a]=best
        if best[0]!='equal': print(a,best[:3],n[:70])
    pickle.dump(PR,open(PF,'wb'))
    print(collections.Counter(v[0].split('@')[0] for v in PR.values()),len(O))
