// NParticleEngine::CParticleSystem::DeleteAllDecals() -- delete every decal of the system: clear its primitives, destroy and pool-free the decal, unlink and free the list node, count it down; then empty the list and zero the decal count
// Leaf: DeleteAllDecals
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF5770, 253 bytes, `ret`. Called from CParticleSystem::Update (0x00AF59A0) right after
//   DeleteAllParticles 0x00AF56E0: the PDB pair is ?DeleteAllParticles / ?DeleteAllDecals@CParticleSystem@NParticleEngine@@QAEXXZ
//   (catalogued "CParticleSystem::DestroyDecals").
// Callees: CParticleSystem::ClearDecal(list<CDecal*>::iterator&) 0x00AF5430 (PDB), CDecal::operator delete 0x00AF8AD0 (PDB
//   ??3CDecal@NParticleEngine@@SIXPAX@Z, a static `__fastcall` pool free), free 0x00BFEA14 (STLport node / vector storage).
// Layout: CDecal (Ego_r.pdb 0x7C, vtable 0x0129F4FC): PrimIDList CArray<CArray<long>> +0x5C, ParentHandleList
//   CArray<CEnginePrimitiveHandle> +0x68 (12-byte STLport vectors; 8-byte polymorphic handles destroyed through their
//   virtual destructor); non-virtual ~CDecal inline. CParticleSystem: Decals list +0x20 (4-byte node pointer),
//   NoActiveDecals +0x4C.
// Shape: a stand-in ClearDecal body sits above the function under `auto_inline(off)` (see there); the PDB's
//   DeleteDecal(iterator&) is inline (ClearDecal, `delete *it`, erase, --NoActiveDecals, return the next
//   node); STLport `_Destroy(first, last)` takes its bounds by value (the end is loaded first); the list clear walks with `victim = n; n = n->next; free(victim)` re-reading the head after every free.
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CDECAL_GETPARENTHANDLE_FORCEINLINE
#define FABLE_RETAIL_CDECAL_CLEAR
#define FABLE_RETAIL_CDECAL_CLEARPARENTHANDLE_ERASE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM_DECAL_OWNERS
#include "engine/CParticleSystem.h"
#include "engine/CDecal.h"
#include "engine/CIEngine.h"
namespace std {
// STLport __copy for the handle vector 0x00440260: out of line in retail. Declared here, its body stands after ClearDecal.
template<> CEnginePrimitiveHandle* FABLE_FASTCALL __copy<CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, int>(CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, const random_access_iterator_tag&, int*);
}
namespace NParticleEngine {
inline CDecal::~CDecal() { }                      // expanded in retail (own copy 0x00AF7C10)

// ClearDecal 0x00AF5430, the body of its own row, sits just above this function in retail; VC7.1 uses what it knows of the callee.
#pragma auto_inline(off)
void CParticleSystem::ClearDecal(std::list<CDecal*>::iterator& it)
{
    CDecal* decal = *it;
    CEnginePrimitiveHandle handle;
    for (long group = 0; decal->GetParentHandle(group, handle); ++group) {
        if (PEngine && !handle.IsNull()) {
            long id;
            for (long index = 0; decal->GetPrimID(group, index, id); ++index)
                PEngine->ClearChildPrimitive(handle, id);
        }
        decal->ClearParentHandle(group);
    }
    decal->ClearAll();
}
#pragma auto_inline(on)

inline std::list<CDecal*>::iterator CParticleSystem::DeleteDecal(std::list<CDecal*>::iterator& it)
{
    ClearDecal(it);
    delete *it;
    std::list<CDecal*>::iterator next = Decals.erase(it);
    --NoActiveDecals;
    return next;
}

void CParticleSystem::DeleteAllDecals()
{
    std::list<CDecal*>::iterator it = Decals.begin();
    while (it != Decals.end())
        it = DeleteDecal(it);
    Decals.clear();
    NoActiveDecals = 0;
}
}

namespace std {
// STLport __copy for the handle vector 0x00440260, out of line in retail; the body is visible (the empty tag of the caller is homed in a live argument slot).
template<>
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline CEnginePrimitiveHandle* FABLE_FASTCALL __copy<CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, int>(CEnginePrimitiveHandle* first, CEnginePrimitiveHandle* last, CEnginePrimitiveHandle* result, const random_access_iterator_tag&, int*)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
}
