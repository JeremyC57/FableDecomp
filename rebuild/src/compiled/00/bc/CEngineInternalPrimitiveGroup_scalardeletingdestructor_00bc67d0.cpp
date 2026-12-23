// Leaf: ?CEngineInternalPrimitiveGroup_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
#pragma optimize("t", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#include "engine/CArray.h"
#include "engine/CEnginePrimitiveHandle.h"
template <> CArray<CEnginePrimitiveHandle>::~CArray();                 // 0x00AF7210, out of line in retail
// Naming (NF423 gen, 2026-11-25): the callee 0x00B9C660 now binds its PDB spelling ??1CEngineInternalPrimitiveOcclusionBase@@UAE@XZ (the T1 tracker target; the self row's
//   Leaf / PDB name sets), called qualified on a declaration of the class (no body, no layout); was the free stand-in ?CEngineInternalPrimitiveGroup_Destruct@@YIXPAX@Z.
class CEngineInternalPrimitiveOcclusionBase { public: virtual ~CEngineInternalPrimitiveOcclusionBase(); };
void* __fastcall CEngineInternalPrimitiveGroup_CompositeScalarDeletingDestructor(void* group, int, unsigned int flags)
{
    reinterpret_cast<CArray<CEnginePrimitiveHandle>*>(static_cast<unsigned char*>(group) + 80)->~CArray();
    reinterpret_cast<CEngineInternalPrimitiveOcclusionBase*>(group)->CEngineInternalPrimitiveOcclusionBase::~CEngineInternalPrimitiveOcclusionBase();
    if (flags & 1)
        operator delete(group);
    return group;
}