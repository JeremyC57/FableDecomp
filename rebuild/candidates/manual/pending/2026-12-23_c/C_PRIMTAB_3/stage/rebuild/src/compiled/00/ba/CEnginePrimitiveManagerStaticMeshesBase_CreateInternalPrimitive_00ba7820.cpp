// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerStaticMeshesBase@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): the manager onto engine/CEnginePrimitiveManagerStaticMeshesBase.h (declaration line 18, virtual, slot 1;
//   FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS) with the PDB parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEnginePrimitiveManagerStaticMeshesBase@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check (NF542-2): Ego_r's
//   twin 0x00A5F8B0 makes the same calls at the same points (operator new / ??0CEngineInternalPrimitiveBase@@QAE@JK@Z three times and the morph-info ctor ??0CEngineInternalPrimitiveMorphInfo@@QAE@XZ). The primitive classes are the shared
//   engine headers since C_PRIMTAB_3 (they were row-local models). Was the row-local non-virtual ?CreateInternalPrimitive@CEnginePrimitiveManagerStaticMeshesBase@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManagerStaticMeshesBase::CreateInternalPrimitive(EEnginePrimitiveType type) -- allocate and construct the internal primitive for a static-mesh type: 8 = static mesh, 10 = morphed static mesh, 12 = static mesh from file; null for any other type or when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BA7820, length 262 bytes (`ret 4`, `this` unused).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long flags)
// @ 0x00B8FF00 ((8, 0xa), (0xa, 8), (0xc, 8)), CEngineInternalPrimitiveMorphInfo::CEngineInternalPrimitiveMorphInfo @ 0x00BAA250
// (manifest label "CTCOpinionSource::CTCOpinionSource" is propagated; it is the morphed mesh's Morph member at +0xac).
// Vtables (rtti-vtables.tsv): 0x012A425C CEngineInternalPrimitiveStaticMesh, 0x012A51B4 CEngineInternalPrimitiveMorphedStaticMesh,
// 0x012A4374 CEngineInternalPrimitiveStaticMeshFromFile.
// Layout/shape: the zero stores belong to the intermediate `__declspec(novtable)` static-mesh base: three init-list words
// (+0x48/+0x4c/+0x50) and, as MEMBER OBJECTS with inline constructors (PDB CEngineInternalPrimitiveMeshBase), the two
// CIVCountedPointers SimulationInfo/MeshEffect (+0x64/+0x68) and the three-byte ThemeChannelDesc (+0x6c). Written as plain
// init-list scalars (the landed 0x00B9E8C0 model) VC7.1 hoists the vtable stores of the member-less classes above the zero
// run and cross-jumps the three bodies into one tail; the member objects keep retail's order (zeros, `lea` of Morph, vtable,
// Morph constructor). Retail sizes: 0xac, 0xe4 (PDB 0xf4: retail containers are narrower), 0xac. The switch lowers to a
// `sub eax,8 / sub eax,2 / sub eax,2` chain with the case-12 body first.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_CTORS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_CTOR_DECL
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMORPHEDSTATICMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESHFROMFILE
#include "engine/CEnginePrimitiveManagerStaticMeshesBase.h"
#include "engine/CEngineInternalPrimitiveMorphedStaticMesh.h"
#include "engine/CEngineInternalPrimitiveStaticMeshFromFile.h"

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerStaticMeshesBase::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    switch (type) {
    case ENGINE_PRIMITIVE_STATIC_MESH:
        return new CEngineInternalPrimitiveStaticMesh;
    case ENGINE_PRIMITIVE_MORPHED_STATIC_MESH:
        return new CEngineInternalPrimitiveMorphedStaticMesh;
    case ENGINE_PRIMITIVE_STATIC_MESH_FROM_FILE:
        return new CEngineInternalPrimitiveStaticMeshFromFile;
    }
    return 0;
}
