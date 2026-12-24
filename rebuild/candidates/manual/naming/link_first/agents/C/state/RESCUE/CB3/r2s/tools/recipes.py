"""recipes.py: for each base class B, the shared header(s) that define it with the right virtual functions, and the smallest preamble of
#define / #include lines (taken from a landed row that uses it) with which it stands alone. work/recipes.pkl"""
import os,re,pickle,collections,glob,subprocess
import ct,sites,need,virt,edit
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'; I=W+'rebuild/include/'
v=virt.V(); inc=pickle.load(open(R+'incl.pkl','rb')); ov=[R+'ov']
D0=re.compile(r'^[ \t]*#[ \t]*(define[ \t]+FABLE_\w+|include[ \t]+["<][^">]+[">])[^\n]*',re.M)
EX={}                                                     # hand/defs.tsv: switches of headers in hand/engine that every row over the class needs
if os.path.exists(S+'/hand/defs.tsv'):
    for l in open(S+'/hand/defs.tsv'): c_,m_=l.rstrip('\n').split('\t'); EX.setdefault(c_,[]).append(m_)
def pre(a):
    t=open(ct.path(a),errors='replace').read(); st=edit.strip(t); out=[]
    # stop at the first line of code
    for l in t.split('\n'):
        s=l.strip()
        if s.startswith('#'):
            m=D0.match(l)
            if m: out.append(re.sub(r'\s+//.*','',m.group(0)).strip())
            elif re.match(r'#\s*(pragma|undef)',s): continue
            else: break
        elif not s or s.startswith('//') or s.startswith('/*') or re.match(r'(class|struct|enum)\s+\w+\s*;',s): continue
        elif '.cpp"' in l: break
        else: break
    return out
X=['#define FABLE_RETAIL_'+z for z in ('CTCBASE','CTHING','CCHARSTRING','DEF_CLASS_BASE','BASE_OBJECT','CINTELLIGENTPOINTER')]+['#include "fable_string.h"','#include "engine/ETCInterfaceType.h"','#include "engine/CThing.h"']
def test(lines,B):
    t='\n'.join(lines)+'\n'
    D=sites.defs(sites.pp('00401067',inc=ov,src=t))
    if B not in D or '/wine/' in D[B]['file']: return None
    r=need.state(D[B]['body'],B,v)
    if r is None or r[0] or r[1]: return None
    e,_,_=ct.row('00401067',inc=ov,src=t+'\nstatic int z=sizeof(%s);\n'%B)
    return D if not e else None
def small(lines,B,hold=()):
    """drops lines that are not needed"""
    i=len(lines)-1
    while i>=0:
        c=lines[:i]+lines[i+1:]
        if lines[i] not in hold and test(c,B): lines=c
        i-=1
    return lines
def recipe(B):
    s=B.split('::')[-1]; U=s.upper(); hs=[]
    for h in glob.glob(I+'**/*.h',recursive=True):
        t=open(h,errors='replace').read()
        if re.search(r'\b(class|struct)\s+'+s+r'\s*(:(?!:)[^;{(]*)?\{',t): hs.append(os.path.relpath(h,I))
    for h in sorted(hs,key=lambda h:(os.path.basename(h)!=s+'.h',len(h))):
        M='#define FABLE_RETAIL_VT_'+B.replace('::','_').upper()
        D=[['#define FABLE_RETAIL_'+U],[],[M],['#define FABLE_RETAIL_'+U,M],[M]+X[:4],[M]+X,['#define FABLE_RETAIL_'+U,M]+X]
        if os.path.exists(R+'ov/'+h) and M.split()[1] in open(R+'ov/'+h,errors='replace').read(): D=[d for d in D if M in d]
        for d in D:
            L=d+['#include "%s"'%h]
            if test(L,B): return small(L,B,(M,) if M in L else ()),h
    for h in sorted(hs,key=lambda h:(os.path.basename(h)!=s+'.h',len(h))):
        c=sorted((len(p),a,p) for a in list(inc.get(h,()))[:400] for p in [pre(a)] if any(h in l for l in p))
        for n,a,p in c[:12]:
            if test(p,B): return small(p,B),h
    return None,hs
if __name__=='__main__':
    import diag as G,sys
    cnt=collections.Counter()
    for t,x in G.T.items():
        rt=G.real.get(t,(None,))[0]
        if not rt: continue
        c=virt.tcls(rt); pc=G.pchain(c)
        for o in x['emit']:
            if x['verdict'][o][0]!='right':
                for b in pc[1:]:
                    if b.split('::')[-1] not in('CBaseClass','CBaseClassNonCopyable','CBase'): cnt[b]+=1
    out={}
    for b,n in cnt.most_common():
        if '<' in b: continue
        r=recipe(b); r=(['#define '+x for x in EX.get(b,()) if '#define '+x not in r[0]]+r[0],)+tuple(r[1:]) if r[0] else r; out[b]=r; print(n,b,r[0] if r[0] else ('NONE',r[1]),flush=True)
    pickle.dump(out,open(R+'recipes.pkl','wb'))
    # bases with a shared header that has not the whole list yet: vtopt.py takes them, the base of a base first
    dep=lambda c:len(G.pchain(c)); ds=[b for b,r in out.items() if not r[0] and any(os.path.basename(h) in(b.replace('::','_')+'.h',b.split('::')[-1]+'.h') for h in r[1])]
    open(R+'needopt.txt','w').write(' '.join(sorted(ds,key=dep)))
