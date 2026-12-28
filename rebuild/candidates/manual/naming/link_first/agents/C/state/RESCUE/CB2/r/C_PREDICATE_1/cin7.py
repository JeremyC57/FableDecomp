import os
os.environ.setdefault('S','/tmp/claude-0/s/912842151751/scratchpad')
from cin5 import *
src=open(S+'/tmp1/pr/r4.py').read(); i=src.index("def crate(n)"); j=src.index("def mk4"); exec(src[i:j])
def c(refs='D12BC',ct=0,spec=ALL,da=1,far='',**k):
    base=refs.replace('1','').replace('2',''); t=v(base,ct=ct,spec=spec,da=da,**k)
    ns=[int(x) for x in refs if x in '12']; q=''.join(crate(n) for n in ns)
    # second crate: helper prototype only once
    p='bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);\n'
    if q.count(p)>1: a,b=q.split(p,1)[0]+p,q.split(p,1)[1].replace(p,''); q=a+b
    t=one(t,'typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *CinemaAllocator)','typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *CinemaAllocator)')
    i=t.index('namespace {\ntypedef NScript::CPersonalScript_EmptyScript CinemaScript'); t=t[:i]+q+t[i:]
    ls=t.split('\n'); at=[n for n,l in enumerate(ls) if re.match(r'(CinemaAllocator Get|CCountedPointer<CEntityScriptBase> \(FABLE_FASTCALL \*GetDragon)',l)][0]
    for n,ch in enumerate(refs):
        if ch in '12': ls.insert(at+n,'CinemaAllocator GetCrate%sAllocator() { return &CinemaScript::CCrate%s::Alloc; }'%(ch,ch))
    return '\n'.join(ls)
if __name__=='__main__':
    V={}
    for r in('D12BC','D1BC','DBC12','12BC','1D2BC','D12B','12DBC'): V[r+'_all']=c(r)
    for r in('D12BC','D1BC','D12B'): V[r+'_ct']=c(r,ct=1,spec=()); V[r+'_noct']=c(r,spec=()); V[r+'_ct_cl']=c(r,ct=1,cl=1,spec=())
    crep([(n,t,F0) for n,t in V.items()])
