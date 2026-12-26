// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManager2DStaticMeshes@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF560 (2026-11-30, NF554-1 slot-named row; NF557 B2's recipe, the 0x00BD6B90 form): the manager onto engine/CEnginePrimitiveManager2DStaticMeshes.h
//   (declaration line 16, virtual, slot 1; FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS) with the PDB parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb /
//   FableWin.pdb ?CreateInternalPrimitive@CEnginePrimitiveManager2DStaticMeshes@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z, retail `ret 4`.
//   Second check (NF542-2): Ego_r's twin 0x00A5B220 makes the same calls at the same points (operator new, ??0CEngineInternalPrimitiveBase@@QAE@JK@Z,
//   ??0CBaseClass@@QAE@XZ; `ret 4` on all three exits). The primitive classes are the shared engine headers since C_PRIMTAB_3 (they were row-local models). Was the row-local
//   non-virtual ?CreateInternalPrimitive@CEnginePrimitiveManager2DStaticMeshes@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManager2DStaticMeshes::CreateInternalPrimitive(EEnginePrimitiveType type) -- only for type 0x24: allocates and constructs a 2D static mesh primitive (0x130 bytes); null otherwise or when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9E8C0, length 136 bytes (144 with padding).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long flags)
// @ 0x00B8FF00 (with (0x24, 0x80000000)), CBaseClass::CBaseClass @ 0x0099A2D0 (the orientation interpolator's base).
// Vtables (rtti-vtables.tsv): 0x012A42E4 = CEngineInternalPrimitive2DStaticMesh, 0x01239824 = C3DOrientationInterpolator.
// Shape: the type test returns 0 before any register is saved; the inline constructor runs the base constructor, an
// intermediate `__declspec(novtable)` base's initialisers (+0x48/+0x4C/+0x50, +0x64/+0x68 words and the +0x6C..+0x6E bytes,
// all from one `xor ebx,ebx` zero register -- as initialisers of the derived class they sink below the vtable store),
// the derived vtable store, then the member objects in declaration order: a four-word block at +0xC4 with an inline
// zeroing constructor (stored after the vtable) and the orientation interpolator at +0xD4 (CBaseClass call + its vtable).
// The constructors are FABLE_FORCEINLINE in the shared headers (VC7.1 keeps a constructor of this size out of line). The members are those of the
// shared header (Ego_r.pdb).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_CTORS
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DSTATICMESH
#define FABLE_RETAIL_STATIC_2D_TRANSFORM_PASS30
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#include "engine/CEnginePrimitiveManager2DStaticMeshes.h"
#include "engine/CEngineInternalPrimitive2DStaticMesh.h"

CEngineInternalPrimitiveBase* CEnginePrimitiveManager2DStaticMeshes::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type != ENGINE_PRIMITIVE_2D_STATIC_MESH)
        return 0;
    return new CEngineInternalPrimitive2DStaticMesh;
}
