"""locshare.py OUTDIR FAM[,FAM] ROW... : takes the local models of the families' classes out of a row's text and puts the shared headers in; writes OUTDIR/ROW.cpp. compile and check: locchk.py"""
import re,sys,glob,os
FAM={
 'shader':(dict.fromkeys('CShaderBase CPixelShaderData CVertexShaderData CPixelShader CVertexShader'.split()),['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CVERTEXSHADER','FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE'],['fable_string.h','engine/CShaderBase.h','engine/CPixelShader.h','engine/CVertexShader.h']),
 'string':(dict.fromkeys(['CCharString','CCharStringData']),['FABLE_RETAIL_CCHARSTRING'],['fable_string.h']),
 'wstring':(dict.fromkeys(['CWideString','CWideStringData']),['FABLE_RETAIL_CWIDESTRING'],['fable_string.h']),
 'noncopy':(dict.fromkeys(['CBaseClassNonCopyable']),[],['engine/CBaseClassNonCopyable.h']),
}
SUF=r'(?:_Retail|_retail|Object|View|ConstructorView|_[0-9a-f]{8}|_[0-9a-f]{8}_Retail)?'
def blocks(t):          # top-level class definitions: name, start, end
    c=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',lambda m:' '*len(m[0]) if '\n' not in m[0] else re.sub(r'[^\n]',' ',m[0]),t,flags=re.S); out=[]
    for m in re.finditer(r'(?m)^[ \t]*(?:template\s*<[^{;]*?>\s*)?(?:class|struct|enum|union)\s+(?:__declspec\(\w+\)\s*|FABLE_\w+\s+)?(\w+)\s*(?::[^;{()]*)?\{',c):
        if out and m.start()<out[-1][2]: continue
        d=0; i=m.end()-1
        while i<len(c):
            if c[i]=='{': d+=1
            elif c[i]=='}':
                d-=1
                if d==0: break
            i+=1
        j=c.find(';',i)
        if j<0: continue
        k=t.find('\n',j); out.append((m[1],m.start(),(k if k>=0 else len(t))+1))
    return out
def conv(t,fams):
    want={}; defs=[]; inc=[]
    for f in fams:
        for n in FAM[f][0]: want[n]=n
        defs+=[x for x in FAM[f][1] if x not in defs]; inc+=[x for x in FAM[f][2] if x not in inc]
    B=blocks(t); alias={}; rm=[]
    for n,a,b in B:
        for w in want:
            if re.fullmatch(w+SUF,n): rm.append((a,b,n)); alias[n]=w; break
    if not rm: return None,[]
    # stand-in data classes that only the removed classes use
    keep=t
    for a,b,n in sorted(rm,reverse=True): keep=keep[:a]+keep[b:]
    for n,a,b in B:
        if n not in alias and not re.search(r'\b'+n+r'\b',re.sub(r'(?s)(?:class|struct)\s+'+n+r'\b[^;{]*\{.*?\n\};','',re.sub(r'//[^\n]*','',keep))) and any(re.search(r'\b'+n+r'\b',t[x:y]) for x,y,_ in rm): rm.append((a,b,n))
    rm.sort(); p=rm[0][0]; o=t
    for a,b,n in reversed(rm): o=o[:a]+('@@PRE@@' if a==p else '')+o[b:]
    for n,w in alias.items():
        if n!=w: o=re.sub(r'\b'+n+r'\b',w,o)
    have=set(re.findall(r'(?m)^\s*#\s*define\s+(\w+)',o)); hi=set(re.findall(r'#include "([^"]+)"',o))
    o=o.replace('@@PRE@@',''.join(f'#include "{x}"\n' for x in inc if x not in hi))
    nd=''.join(f'#define {x}\n' for x in defs if x not in have)
    m=re.search(r'(?m)^(?!//)',o); o=o[:m.start()]+nd+o[m.start():]
    return re.sub(r'\n{3,}','\n\n',o),[n for _,_,n in rm]
if __name__=='__main__':
    os.makedirs(sys.argv[1],exist_ok=True)
    for r in sys.argv[3:]:
        f=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; t,rm=conv(open(f,errors='replace').read(),sys.argv[2].split(','))
        if t is None: print(r,'no local class of the family'); continue
        open(f'{sys.argv[1]}/{r}.cpp','w').write(t); print(r,'removed',' '.join(rm))
