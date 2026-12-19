// Flags: 
// Leaf: ?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle&, const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc&) -- replace a repeated-static-mesh primitive's descriptor fields, derived fade values, and conditional mesh load
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail body: 0x00B991D0, 0x127 bytes. Native callers: 0x00B9AB96 (new repeated-mesh primitive) and 0x00B31FE6 (renderer forwards to manager at +0x290).
// PDB signatures in both ghidra_out/egor_pdb_names.tsv (0x00A513C0) and fablewin_pdb_names.tsv (0x02ECF4D0) identify this method and its const handle/descriptor references; donor addresses are not treated as retail addresses.
// Actual layout headers are included below. The base and repeated-mesh headers are separate ABI views of the same native object: the target writes the named base prefix through +0x28 and named repeated-mesh fields from +0x50; the eight bytes at +0x48 remain opaque. No inheritance claim is needed for these field accesses.
// CAddMeshDesc fields follow ghidra_out/struct_layouts_egor.tsv (size 0x68), including CEngineFadeDistance.FadeBeginDistance/MaxDrawDistance. CEnginePrimitiveHandle has no generated header: its actual RTTI vtable is 0x0122F598 and native callers establish its Data pointer at +4. This is a data-only ABI view; the selected function does not call its virtuals or construct it.
// 0x01436E80 is a global object pointer used elsewhere as the view record. This body reads only its byte at +4; the byte's native meaning is unresolved, so it stays an unnamed descriptive view field.
// 0x00A256F0 is the native C3DMeshInfo::BeginLoading(C3DMeshInfo*, unsigned long, bool, bool) call, confirmed by manifest signature. 0x00A23C50 is only known from the call sequence as ECX=MeshInfo, one stack argument, and a three-byte RET 4 body; the neutral call view below does not claim its owner or meaning.
// Name (LF3 link-first, 2026-12-19, kit LF3_RENDER_2): the row now defines the Ego_r.pdb + FableWin.pdb public member (guarded opt-in
//   FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_UPDATEREPEATEDSTATICMESH), the tail-jump target of CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh 0x00B31FE0; was the CEnginePrimitiveManagerRepeatedStaticMeshes_Methods stand-in.
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_UPDATEREPEATEDSTATICMESH
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
// Name (round 7, NF53): 0x00A23C50 is ?BeginLoadingTextures@C3DMeshInfo@@QBEXW4EBankLoadPriority@@@Z (Ego_r.pdb donor 0x00B5FEA0, between
//   HasPhysicsMesh and AreTexturesLoaded; retail an empty `ret 4`), called with priority 1 = BANK_LOAD_PRIORITY_NORMAL, and 0x00A256F0
//   ?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z; both on the shared engine/C3DMeshInfo.h (_ISLOADED, _BEGINLOADINGTEXTURES). Was a renaming-macro
//   include of the header with a local derived C3DMeshInfo and two call views (C3DMeshInfoLoadingCallView, C3DMeshInfoRet4CallView).
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_BEGINLOADINGTEXTURES
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CEngineRenderEnums.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"

#include "engine/C3DVector.h"

class C3DBoundingBox { public:
    C3DVector MinCoord;
    C3DVector MaxCoord;
};

class C3DBoundingSphere { public:
    C3DVector Center;
    float Radius;
};

class C4DVector { public:
    float X;
    float Y;
    float Z;
    float W;
};

struct CSubsectionElement {
    float BoundingSphereCenterX[4];
    float BoundingSphereCenterY[4];
    float BoundingSphereCenterZ[4];
    float BoundingSphereRadius[4];
    unsigned char ObjectCount[4];
    unsigned char StartIndex[4];
    unsigned char SubSectionOffset[4];
    unsigned char Pad[4];
};

class CEngineFadeDistance { public:
    float FadeBeginDistance;
    float MaxDrawDistance;
};

namespace NEnginePrimitiveManagerRepeatedStaticMeshes {
struct CAddMeshDesc {
    C3DMeshInfo* MeshInfo;
    float MaxScale;
    float* VectorNormals;
    long ObjectCount;
    CSubsectionElement* SubSections;
    C3DBoundingBox BoundingBox;
    C3DBoundingSphere BoundingSphere;
    CEngineFadeDistance FadeDist;
    C4DVector* ObjectOffsets;
    C4DVector* ObjectMatricies;
    unsigned long EnginePrimitiveFlags;
    long AlphaRef;
    float AlphaMipBias;
    bool Persistent;
    unsigned long EPFFlags;
    unsigned char* WindDelayArray;
    float WindScaleFactor;
};
}

class CEnginePrimitiveHandle { public:
    void* NativeVTable; // actual RTTI vtable 0x0122F598; this body only reads Data
    CEngineInternalPrimitiveRepeatedStaticMesh* Data;
};

struct SViewRecord_01436E80 {
    unsigned char UnknownPrefix[4];
    unsigned char NativeByteAt4;
};
class CEnginePrimitiveRenderer;
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80 (the engine's primitive-renderer component; Codex name fix 2026-11-10)
// The members read here are modelled by the local SViewRecord_01436E80 view of that object (name debt: the shared
// engine/CEnginePrimitiveRenderer.h retail branch).

void CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(
    const CEnginePrimitiveHandle& handle,
    const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc)
{
    CEngineInternalPrimitiveRepeatedStaticMesh* primitive = handle.Data;
    CEngineInternalPrimitiveBase* base = reinterpret_cast<CEngineInternalPrimitiveBase*>(primitive);

    primitive->MeshInfo = desc.MeshInfo;
    primitive->VectorNormals = desc.VectorNormals;
    primitive->ObjectCount = desc.ObjectCount;
    base->EnginePrimitiveFlags = desc.EnginePrimitiveFlags;
    base->Alpha = 0xff;
    base->AlphaRef = (unsigned char)desc.AlphaRef;
    base->AlphaMipBias = desc.AlphaMipBias;
    primitive->SubSections = desc.SubSections;
    *reinterpret_cast<C3DBoundingBox*>(primitive->BoundingBox) = desc.BoundingBox;
    *reinterpret_cast<C3DBoundingSphere*>(primitive->BoundingSphere) = desc.BoundingSphere;
    primitive->MaxScale = desc.MaxScale;
    primitive->WindDelayArray = desc.WindDelayArray;
    primitive->WindScaleFactor = desc.WindScaleFactor;
    primitive->ObjectMatricies = desc.ObjectMatricies;
    primitive->ObjectOffsets = desc.ObjectOffsets;

    primitive->AlphaTransformOffset = desc.FadeDist.FadeBeginDistance /
        (desc.FadeDist.MaxDrawDistance - desc.FadeDist.FadeBeginDistance) + 1.0f;
    primitive->AlphaTransformMult = 1.0f /
        (desc.FadeDist.FadeBeginDistance - desc.FadeDist.MaxDrawDistance);
    float alpha = (float)desc.AlphaRef * (1.0f/255.0f);
    base->FadeDistance_MaxDrawDistance = (1.0f - alpha) * desc.FadeDist.MaxDrawDistance +
        alpha * desc.FadeDist.FadeBeginDistance;
    base->FadeDistance_FadeBeginDistance = desc.FadeDist.FadeBeginDistance;

    C3DMeshInfo* meshInfo = primitive->MeshInfo;
    if (!((SViewRecord_01436E80*)NEngineInternal::GPPrimitiveRenderer)->NativeByteAt4) {
        meshInfo->BeginLoading(0, false, false);
        meshInfo->BeginLoadingTextures(BANK_LOAD_PRIORITY_NORMAL);
    }
}

#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(C3DBoundingBox) == 0x18);
FABLE_STATIC_ASSERT(sizeof(C3DBoundingSphere) == 0x10);
FABLE_STATIC_ASSERT(sizeof(C4DVector) == 0x10);
FABLE_STATIC_ASSERT(sizeof(CSubsectionElement) == 0x50);
FABLE_STATIC_ASSERT(sizeof(NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc) == 0x68);
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveHandle) == 8);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitiveHandle, Data) == 4);
#endif
