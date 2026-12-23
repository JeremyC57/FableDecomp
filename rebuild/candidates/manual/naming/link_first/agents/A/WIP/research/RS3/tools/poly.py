"""poly(class) -> (header relative to include/, [macros]) that make the shared header's class polymorphic with all of the class's own virtual functions, or (None, why).
The conditions are read from the #if lines round the definition and checked with a preprocessor run (cpp, no compiler)."""
from block import *; from src import *; from hdr import H; import subprocess
_p=ME+'poly.pkl'; _c=pickle.load(open(_p,'rb')) if os.path.exists(_p) else {}
def conds(t,pos):
    """macros that must be defined for the text at pos: positive #ifdef / #if defined() parts of the open conditionals"""
    st=[]
    for m in re.finditer(r'^[ \t]*#[ \t]*(ifdef|ifndef|if|elif|else|endif)\b([^\n]*)',t[:pos],re.M):
        k,a=m.group(1),m.group(2).strip()
        if k in('ifdef','ifndef','if'): st.append((k,a))
        elif k=='else' and st: st[-1]=({'ifdef':'ifndef','ifndef':'ifdef','if':'ifnot','ifnot':'if'}.get(st[-1][0],'x'),st[-1][1])
        elif k=='elif' and st: st[-1]=('if',a)
        elif k=='endif' and st: st.pop()
    o=[]
    for k,a in st:
        if k=='ifdef': o.append(a.split()[0])
        elif k=='if': o+=re.findall(r'(?<!!)\bdefined\s*\(?\s*(\w+)',a)[:1]
    return [x for x in o if x.startswith('FABLE_')]
def guard(p,seen=()):
    """macros of `#ifndef M / #error` guards in p and in what it includes"""
    t=clean(p); return re.findall(r'#ifndef\s+(FABLE_RETAIL_\w+)\s*\n\s*#error',t)
def pp(f,macros):
    src=''.join('#define %s\n'%m for m in macros)+'#include "%s"\n'%f
    r=subprocess.run(['cpp','-P','-undef','-nostdinc','-w','-I',INC,'-I',INC+'engine','-I',ME+'work/stub','-D_MSC_VER=1310','-D_M_IX86=600','-D__cplusplus=1','-'],input=src,capture_output=True,text=True,errors='replace')
    return r.stdout
def poly(c):
    if c in _c: return _c[c]
    n=c.split('::')[-1]; s,v=recs(c); own=[x['rec'][2] for x in (slots_for(c,c) or []) if x['rec'] and x['rec'][1]==c and x['rec'][2]!='__vecDelDtor']
    best=(None,'no shared header'); r=None
    for f,b,bc in sorted(H.get(n,[]),key=lambda h:(not h[0].endswith('/'+n+'.h'),h[0])):
        if not f.startswith('engine/') or f.startswith('engine/_quar') or not f.endswith('.h'): continue
        t=clean(INC+f)
        for s_,br,e,bcl in body(t,n):
            w=t[br:e]
            if 'virtual' not in w and not bcl: continue
            M=conds(t,s_)+guard(INC+f)
            # opt-ins inside the class that hold missing virtual functions
            for q in own:
                for m in re.finditer(r'virtual[^;{]*\b'+re.escape(q)+r'\s*\(',w): M+=conds(t,br+m.start())
            M+= [g for i in closure(INC+f) for g in guard(i)]
            if 'FABLE_RETAIL_DEF_CLASS_BASE' not in M and any(i.endswith(('CIVCountedPointeeBase.h','CResource.h','CDefClassBase.h')) for i in closure(INC+f)): M=['FABLE_RETAIL_DEF_CLASS_BASE']+M
            M=list(dict.fromkeys(M)); o=pp(f,M); d=body(o,n)
            if not d: continue
            w2=o[d[0][1]:d[0][2]]; miss=[q for q in own if not re.search(r'virtual[^;{]*'+re.escape(q)+r'\s*\(',w2)]
            basep=not chain_of(c)[1:] or d[0][3]
            if basep and not miss: r=(f,M); break
            best=(None,'%s lacks %s'%(f,', '.join(miss) if miss else 'the base class'))
        if r: break
    _c[c]=r or best; return _c[c]
def save(): pickle.dump(_c,open(_p,'wb'))
if __name__=='__main__':
    k=C.Counter()
    for l in sys.stdin:
        c=l.strip(); r=poly(c); print(c,r); 
    save()
_q={}
def prelude(c):
    """(macros, includes, preprocessed text) for the header form of class c with all its bases polymorphic, or a string: why not"""
    if c in _q: return _q[c]
    M=[];I=[]
    f,m=poly(c)
    if not f: _q[c]=m; return m
    M+=m; I=[f]
    for b in chain_of(c)[1:]:
        t=pp2(M,I); n=b.split('::')[-1]; d=body(t,n)
        if d and (d[0][3] or not chain_of(b)[1:]) and 'virtual' in t[d[0][1]:d[0][2]]: 
            f2,m2=poly(b); 
            if f2:
                t2=t[d[0][1]:d[0][2]]; own=[x['rec'][2] for x in (slots_for(b,c) or []) if x['rec'] and x['rec'][1]==b and x['rec'][2]!='__vecDelDtor']
                if all(re.search(r'virtual[^;{]*'+re.escape(q)+r'\s*\(',t2) for q in own): continue
                M+=[x for x in m2 if x not in M]
            continue
        f2,m2=poly(b)
        if not f2:
            if b in('CBaseClass','CBaseClassNonCopyable','CInitBaseClass') : continue
            _q[c]='%s: %s'%(b,m2); return _q[c]
        M+=[x for x in m2 if x not in M]; 
        if f2 not in I: I.insert(0,f2)
    t=pp2(M,I); bad=[]
    for b in chain_of(c):
        n=b.split('::')[-1]; d=body(t,n)
        if not d: bad.append(n+' missing'); continue
        w=t[d[0][1]:d[0][2]]; own=[x['rec'][2] for x in (slots_for(b,c) or []) if x['rec'] and x['rec'][1]==b and x['rec'][2]!='__vecDelDtor']
        miss=[q for q in own if not re.search(r'virtual[^;{]*'+re.escape(q)+r'\s*\(',w)]
        if miss: bad.append(n+' lacks '+' '.join(miss))
    _q[c]=(M,I,t) if not bad else '; '.join(bad); return _q[c]
def pp2(M,I):
    src=''.join('#define %s\n'%m for m in M)+''.join('#include "%s"\n'%f for f in I)
    return subprocess.run(['cpp','-P','-undef','-w','-nostdinc','-I',INC,'-I',INC+'engine','-I',ME+'work/stub','-D_MSC_VER=1310','-D_M_IX86=600','-D__cplusplus=1','-'],input=src,capture_output=True,text=True,errors='replace').stdout
