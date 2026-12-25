import glob,re
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_PRIMTAB_1/'
def src(a): return open(glob.glob(f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]).read()
def put(a,t): open(K+f'src/{a}.cpp','w').write(t)
for a in ('00bddb90','00bddc00'):
    t=src(a); o='inline void CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections()'; assert t.count(o)==1; put(a,t.replace(o,'FABLE_FORCEINLINE void CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections()').replace('#define FABLE_RETAIL_CDATAINPUTSTREAM\n','#include "fable_compiler.h"\n#define FABLE_RETAIL_CDATAINPUTSTREAM\n',1))
D='''inline void __fastcall CLocalDetailCacheMap::%s::operator delete(void* p, CMovableResource*)
{
    NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p);
}
inline void __fastcall CLocalDetailCacheMap::%s::operator delete(void* p) { operator delete(p, (CMovableResource*)0); }   // expanded in the deleting destructor %s
'''
t=src('00bde390')
for c,g in (('CObjectCacheGroupCollection','0x00BDF9E0'),('CQuadTreeElement','0x00BDFA10')):
    o=f'inline void __fastcall CLocalDetailCacheMap::{c}::operator delete(void*, CMovableResource*)\n{{\n}}\n'; assert t.count(o)==1; t=t.replace(o,D%(c,c,g))
put('00bde390',t)
t=src('00bddf30'); h=open(K+'src/00bddfb0.cpp').read(); b=h[h.index('#define FABLE_RETAIL_CMOVABLERESOURCE'):h.index('CLocalDetailCacheMap::CQuadTreeElement::~CQuad')]; i=t.index('#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE'); j=t.index('\n'+'CLocalDetailCacheMap::CQuadTreeElement::CQuadTreeElement(CLocal')
put('00bddf30',t[:i]+b.rstrip()+'\n'+t[j:])

o='''// Leaf: ?RemoveObjectCollections@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ
'''
t=open(K+'src/00bdda50.cpp').read(); print(t[:900])
