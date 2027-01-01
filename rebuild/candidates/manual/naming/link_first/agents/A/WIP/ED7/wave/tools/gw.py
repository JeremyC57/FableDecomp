"""gw.py STAGE MODE ROWS.. : texts of the GetPItem wave. MODE h = the local CBaseIntelligentPointer / CIntelligentPointer<T> go, engine/CIntelligentPointer.h comes (switches from what the local class has);
MODE m = the local derived class stays, its member is called Get (the name in the PDBs). Calls on derived pointers: GetPItem() -> Get(). Prints what it could not do."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
def mask(t):
    """comments and strings blanked, same length"""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',lambda m: re.sub(r'[^\n]',' ',m[0]),t,flags=re.S)
def block(k,m):
    """end of the class whose head is the match m (after its ';')"""
    i=k.index('{',m.start()); n=0
    for j in range(i,len(k)):
        n+=(k[j]=='{')-(k[j]=='}')
        if n==0: break
    return k.index(';',j)+1
HB=re.compile(r'(?:class|struct)\s+CBaseIntelligentPointer\b[^;{}()]*\{'); HD=re.compile(r'template\s*<\s*(?:class|typename)\s+(\w+)\s*>\s*(?:class|struct)\s+CIntelligentPointer\b[^;{}()]*\{')
def cut(t,a,b,ins=''):
    """t without [a,b): a line that is then empty or a comment goes too; ins = the lines that come in its place"""
    s=t.rfind('\n',0,a)+1; e=t.find('\n',b); e=len(t) if e<0 else e; L,R=t[s:a],t[b:e]
    if not L.strip() and (not R.strip() or R.strip().startswith('//')): return t[:s]+ins+t[e+1:]
    return t[:a]+('\n'+ins if ins else '')+t[b:]
def calls(t):
    k=mask(t); o=[]; i=0
    for m in re.finditer(r'(CBaseIntelligentPointer\s*::\s*)?\bGetPItem\b',k):
        if m[1]: continue
        o.append(t[i:m.start()]+'Get'); i=m.end()
    return ''.join(o)+t[i:]
def sw(body):
    """switches for what the local derived class declares"""
    b=re.sub(r'\s+','',body); r=[]
    if re.search(r'CIntelligentPointer\(constCIntelligentPointer(<T>)?&\w*\);',b): r.append('COPY_OUTOFLINE')
    elif re.search(r'CIntelligentPointer\(constCIntelligentPointer(<T>)?&\w*\)[:{]',b): r.append('COPY')
    if re.search(r'operator=\(constCIntelligentPointer(<T>)?&\w*\);',b): r.append('ASSIGN_OUTOFLINE')
    elif re.search(r'operator=\(constCIntelligentPointer(<T>)?&\w*\)\{',b): r.append('ASSIGN')
    if re.search(r'CIntelligentPointer\((const)?T\*(const)?\w*\);',b): r.append('CTOR_OUTOFLINE')
    return r
def hdr(t,extra=()):
    k=mask(t); B=HB.search(k); D=HD.search(k)
    if not D: return None,'no local CIntelligentPointer<T>'
    if k.count('CBaseIntelligentPointer::')and re.search(r'\w[\w\s\*&]*\bCBaseIntelligentPointer\s*::\s*\w+\s*\([^;{}]*\{',k): return None,'a member of the base is defined here'
    de=block(k,D); s=['','_POINTEE_OPAQUE','_SETPOINTER_T']+['_'+x for x in sw(k[D.start():de])]+['_'+x for x in extra]
    ins=''.join('#define FABLE_RETAIL_CINTELLIGENTPOINTER%s\n'%x for x in dict.fromkeys(s))+'#include "engine/CIntelligentPointer.h"\n'
    t=cut(t,D.start(),de,ins); k=mask(t); B=HB.search(k)
    if B: t=cut(t,B.start(),block(k,B))
    for n in('CBaseObjectPointer','CBaseObject'):
        k=mask(t); u=[m for m in re.finditer(r'\b%s\b'%n,k)]
        m=re.search(r'(?:class|struct)\s+%s\s*;'%n,k)
        if m and len(u)==1: t=cut(t,m.start(),m.end())
    return calls(t),''
def mini(t):
    k=mask(t)
    if not re.search(r'\*\s*GetPItem\s*\(\s*\)\s*const',k): return None,'no member'
    o=[]; i=0
    for m in re.finditer(r'(CBaseObject\s*\*\s*|CBaseIntelligentPointer\s*::\s*)?\bGetPItem\b',k):
        if m[1]: continue
        o.append(t[i:m.start()]+'Get'); i=m.end()
    return ''.join(o)+t[i:],''
if __name__=='__main__':
    st,mode=os.path.abspath(sys.argv[1]),sys.argv[2]; n=0
    for a in sys.argv[3:]:
        a,_,x=a.partition('+'); s='rebuild/src/compiled/'+C()[a]['Source']; t=open(W+s,encoding='latin1',newline='').read(); u,why=(hdr(t,[y for y in x.split('+') if y]) if mode=='h' else mini(t))
        if u is None or u==t: print(a,'NOT DONE',why or 'no change'); continue
        os.makedirs(os.path.dirname(st+'/'+s),exist_ok=True); open(st+'/'+s,'w',encoding='latin1',newline='').write(u); n+=1
    print('texts',n)
