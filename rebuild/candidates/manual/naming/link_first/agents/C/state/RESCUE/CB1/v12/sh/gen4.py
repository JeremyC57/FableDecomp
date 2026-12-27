# the simple family rows on the shared classes: landed comments kept, the local class replaced by the shared header
import os,re,glob
L=os.environ['L']; D=L+'/v12/sh/src/'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/'
HD={'Throw':'ThrowPredictive','Projectile':'ProjectilePredictive','QueenHornetShot':'SpreadShotProjectile'}
def com(s):
    o=[]; skip=False
    for l in s.split('\n'):
        if not l.startswith('//'):
            if o and l.strip() and not l.startswith('#pragma'): break
            continue
        if re.match(r'// (Header:|No shared header|Header )',l): skip=True; continue
        if skip and l.startswith('//   '): continue
        if skip and re.match(r'// (NThingShot::CTCShotDefinitionBase \(RTTI)',l): continue
        skip=False; o.append(l)
    return '\n'.join(o)
def wr(a,c,body,s,pre=''):
    h=HD.get(c,c); open(D+a+'.cpp','w').write(com(s)+'\n#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES\n#include "engine/NThingShot_CTCShotDefinition%s.h"\n%s'%(h,body))
N='NThingShot::CTCShotDefinition'
for a in open(L+'/v12/sh/more.lst').read().split():
    p=glob.glob(H+'*/*/*_%s.cpp'%a)[0]; s=open(p,encoding='latin-1').read().replace('\r',''); b=os.path.basename(p)
    m=re.search(r'// Leaf: (\S+)',s)
    if not m: continue
    m=re.match(r'\?(StatGetClassTypeName|GetClassTypeName|Alloc|GetStatToModifyOnHit|IsNegatedHit|IsCreateParticleEffectOnHit)@CTCShotDefinition(\w+)@NThingShot@@',m[1])
    if not m: continue
    f,c=m[1],m[2]; size='#pragma optimize("s", on)\n' if re.search(r'#pragma optimize\("s", ?on\)',s) else ''
    if f=='StatGetClassTypeName': body='''
namespace {
// Fidelity: scaffolding, not retail: takes the address of the in-class StatGetClassTypeName so this object emits it out of line as a
// pick-any COMDAT (retail 0x%s is that out-of-line copy). Internal to this TU; never called.
CCharString (__fastcall* ReferenceStatGetClassTypeName())()
{
    return &%s%s::StatGetClassTypeName;
}
}
'''%(a.upper(),N,c)
    elif f=='GetClassTypeName':
        r=re.search(r'\n\{\n(    return [^\n]*\n)\}',s)[1]; body='\n%sCCharString %s%s::GetClassTypeName() const\n{\n%s}\n'%(size,N,c,r)
    elif f=='Alloc': body='\n%sCTCBase* __fastcall %s%s::Alloc(CThing& thing)\n{\n    return new CTCShotDefinition%s(thing);\n}\n'%(size,N,c,c)
    else:
        t=re.search(r'\nbool (?:NThingShot::)?CTCShotDefinition\w+::(\w+\([^)]*\)(?: const)?)\n(\{.*?\n\})',s,re.S); body='\n%sbool %s%s::%s\n%s\n'%(size,N,c,t[1],t[2])
    wr(a,c,body,s); print(a,f,c,'size' if size else '')
