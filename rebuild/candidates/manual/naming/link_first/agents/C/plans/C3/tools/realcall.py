#!/usr/bin/env python3
"""realcall.py ROOT LIST.tsv [--write]     LIST: row<TAB>used mangled name<TAB>landed destructor (??1C@@..)
In the row's own source: every call of the stand-in (a one-argument function `f(E);`, or a member `O.m();` / `O->m();` / `O.~S();`) becomes a call of the
real destructor through a cast, `reinterpret_cast<C*>(..)->C::~C();`, the form landed rows use already (0x00927BE0, 0x008FE880). The stand-in's declaration line
goes; the class comes from its shared header. Refuses (REFUSED line, file not written) when: C is defined in the file itself, the stand-in is a guard object whose
destructor the compiler calls, the declaration is not there exactly once, or no call is found. It never touches a held row: filter the list first."""
import sys,os,re
HDR={'CCharString':'#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n','CWideString':'#define FABLE_RETAIL_CWIDESTRING\n#include "fable_string.h"\n','CBaseClass':'#include "engine/CBaseClass.h"\n'}
def names(x):
    if x[0]=='@': return re.sub(r'@\d+$','',x[1:]),None
    m=re.match(r'\?\?1(\w+)@',x)
    if m: return '~'+m.group(1),m.group(1)
    m=re.match(r'\?(\w+)@@Y',x)
    if m: return m.group(1),None
    m=re.match(r'\?(\w+)@(\w+)@',x)
    return m.group(1),m.group(2)
def code(t): return re.sub(r'//[^\n]*|/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m.group(0)),t,flags=re.S)
def edit(t,x,p):
    C=re.match(r'\?\?1(\w+)@@',p).group(1)
    if C not in HDR: return None,'no header rule for '+C
    f,cls=names(x); b=code(t)
    own=[]
    for K in ('CCharString','CWideString') if C!='CBaseClass' else ('CBaseClass',):
        m=re.search(r'^[ \t]*(class|struct)\s+%s\b\s*(:[^{;]*)?\{[^{}]*\}\s*;[^\n]*\n?'%K,b,re.M)
        if m: t=t[:m.start()]+t[m.end():]; b=code(t); own.append(K)   # the local model goes, the shared header takes its place
        elif re.search(r'\b(class|struct)\s+%s\b\s*[:{]'%K,b): return None,'%s is defined in the file: use the shared header by hand'%K
    fe=re.escape(f); n=0
    if cls is None:
        d=[m for m in re.finditer(r'^[ \t]*(?:extern\s+)?(?:"C"\s+)?void\s+(?:__fastcall|FABLE_FASTCALL)\s+%s\s*\([^;{)]*\)\s*;[^\n]*\n'%fe,t,re.M)]
    else:
        d=[m for m in re.finditer(r'(?:\bvoid\s+)%s\s*\(\s*\)\s*;'%fe if f[0]!='~' else r'%s\s*\(\s*\)\s*;'%fe,b) if not re.search(r'(\.|->)\s*$',b[:m.start()])]
    if len(d)!=1: return None,'declaration found %d times'%len(d)
    m=d[0]; t2=t[:m.start()]+' '*(m.end()-m.start()) if cls else t[:m.start()]
    t=(t[:m.start()]+t[m.end():]); b=code(t)
    out=[];i=0
    if cls is None:
        for q in re.finditer(r'(?<![\w.>])%s\s*\('%fe,b):
            j=q.end();k=1
            while k: k+={'(':1,')':-1}.get(b[j],0); j+=1
            out.append((q.start(),j,'reinterpret_cast<%s*>(%s)->%s::~%s()'%(C,t[q.end():j-1].strip(),C,C)))
    else:
        for q in re.finditer(r'((?:this->)?[A-Za-z_]\w*(?:(?:\.|->)[A-Za-z_]\w*|\[[^\]\n]*\])*)\s*(\.|->)\s*%s\s*\(\s*\)'%fe,b):
            o=q.group(1); out.append((q.start(),q.end(),'reinterpret_cast<%s*>(%s%s)->%s::~%s()'%(C,'&' if q.group(2)=='.' else '',o,C,C)))
    if not out: return None,'no call found (compiler-made call: by hand)'
    for a,z,s in reversed(out): t=t[:a]+s+t[z:]
    if re.search(r'(?<!\w)%s\b'%fe,code(t)): return None,'%s still used'%f
    # include: before the first line of code
    mac=HDR[C].split('\n')[0]; have='fable_string.h"' in t if C!='CBaseClass' else HDR[C].strip() in t
    if have:
        if C!='CBaseClass' and mac not in t: return None,'file includes fable_string.h without '+mac.split()[1]+': by hand'
        return t,'%d call(s)'%len(out)
    L=t.split('\n');k=0
    while k<len(L) and (not L[k].strip() or L[k].lstrip().startswith('//')): k+=1
    return '\n'.join(L[:k])+('\n' if k else '')+''.join('#define FABLE_RETAIL_%s\n'%K.upper() for K in own if K!=C and C!='CBaseClass')+HDR[C]+'\n'.join(L[k:]),'%d call(s)'%len(out)
def main():
    root=sys.argv[1]; idx={}; bad=0
    for r,_,fs in os.walk(root+'/rebuild/src/compiled'):
        for f in fs:
            m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
            if m: idx.setdefault(m.group(1),r+'/'+f)
    for l in open(sys.argv[2]):
        row,x,p=l.rstrip('\n').split('\t')[:3]; s=open(idx[row],newline='').read(); n,why=edit(s,x,p)
        print(row,'OK' if n else 'REFUSED',why,x[:60],sep='\t'); bad+=n is None
        if n and '--write' in sys.argv:
            if os.path.islink(idx[row]): os.unlink(idx[row])
            open(idx[row],'w',newline='').write(n)
    return bad>0
if __name__=='__main__': sys.exit(main())
