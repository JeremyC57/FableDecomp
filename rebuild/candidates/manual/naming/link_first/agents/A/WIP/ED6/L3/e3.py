"""e3.py : vector<float> copy constructor rows -> w/e3"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/e3/'"))
T={}
p,t=rd('00477428'); i=t.index('#include "fable_compiler.h"')
t='''// std::vector<float>::vector(const vector& x) -- STLport copy constructor: a base for x.size() elements, then the elements
// Leaf: ??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00477428, 56 bytes, `ret 4`, size code.
// Name: the callers copy vector<float> members: CEngineLocalDetailLayerDef::SpacingFromLayer 0x0047740C and COpinionSet::OpinionValues (Ego_r.pdb: CArray<float>).
// Calls: _Vector_base<float>::_Vector_base 0x00450E3A, std::__uninitialized_copy<const float*, float*> 0x0045EFE5.
// Form: the copy goes through the three-argument uninitialized_copy, which makes the tag; with a direct call of __uninitialized_copy the tag's
// address is pushed before _M_start is read. Both empty temporaries (allocator and tag) lie in the high byte of the argument's place.
'''+t[i:]
a=t.index('void** __fastcall __uninitialized_copy('); b=t.index('template <class _Tp, class _Alloc> class _Vector_base'); t=t[:a]+'''template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);   // 0x0045EFE5
template <class _InputIter, class _ForwardIter>
FABLE_FORCEINLINE _ForwardIter uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result)
{
    return __uninitialized_copy(__first, __last, __result, __true_type());
}

'''+t[b:]
assert t.count('template class vector<void*>;')==1; t=t.replace('template class vector<void*>;','template class vector<float>;'); T['00477428']=t
T['004773f1']='''// CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other) -- copy constructor: the base, then the two vectors
// Leaf: ??0CEngineLocalDetailLayerDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004773F1, 51 bytes, `ret 4`, size code.
// Calls: CParentDefClassBase's copy constructor 0x0046EE98, vector<float>'s 0x00477428 (SpacingFromLayer) and vector<CEngineLocalDetailObjectDef>'s 0x004774D6 (Objects).
// The class comes from the shared header; the members are named in Ego_r.pdb. Class table 0x012362E4 (RTTI).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CENGINELOCALDETAILLAYERDEF_COPY_CTOR_DECL
#include "engine/CEngineLocalDetailObjectDef.h"
#include "engine/CEngineLocalDetailLayerDef.h"

CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other)
    : CParentDefClassBase(other)
    , SpacingFromLayer(other.SpacingFromLayer)
    , Objects(other.Objects)
{
}
'''
for a,t in T.items(): wr(rd(a)[0],t)
p,t=rd('0045702e'); o='#define FABLE_RETAIL_COPINIONSET_COPY_DECL_ONLY   // the scaffold below copies the class; retail keeps this copy constructor at 0x00477428\n'; assert o in t
t=t.replace(o,'#define FABLE_RETAIL_COPINIONSET_COPY_DECL_ONLY   // the scaffold below copies the class; COpinionSet\'s copy constructor is 0x0067BF90, which calls that of vector<float> 0x00477428\n'); wr(p,t); T['0045702e']=t
open(D+'rows','w').write('\n'.join(T)+'\n')
