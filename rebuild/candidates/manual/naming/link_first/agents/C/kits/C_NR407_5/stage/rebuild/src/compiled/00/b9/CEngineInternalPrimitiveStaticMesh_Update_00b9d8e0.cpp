// CEngineInternalPrimitiveStaticMesh::Update(const CEnginePrimitive& primitive, unsigned long flags) -- applies a static-mesh descriptor: looks the mesh up in the engine mesh bank (also used as the shadow mesh), scale = size / 100, alpha / tint / cloth flag / mesh effect / theme channel, rebuilds the object matrix and the fade distances, and marks the fade distance as overridden
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Leaf: ?Update@CEngineInternalPrimitiveStaticMesh@@UAEXABVCEnginePrimitive@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9D8E0, length 160 bytes (`ret 8`). Constant 0.01f @ 0x01230A5C.
// Callees: the mesh bank lookup @ 0x00A24280 (thiscall on [[0x01436E98]+0x10]; the manifest's "CTCInventoryAbilities::GetAbilityLevel" is
// a propagated label), the old mesh effect's virtual slot 1 (Destroy at zero count), CalcObjectMatrix @ 0x00BEBAA0 (`__fastcall`: matrix
// in ecx, position in edx, right-handed set and scale on the stack), CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults
// @ 0x00B8FD40.
// Layout: descriptor = PDB CEnginePrimitiveStaticMesh (76 bytes); target = PDB CEngineInternalPrimitiveBase (EnginePrimitiveFlags +0x0C,
// Alpha +0x27, flag byte +0x34 with OverrideFadeDistance bit 2) + CEngineInternalPrimitiveMeshBase (MeshInfo +0x50, ShadowMeshInfo
// +0x54, Scale +0x58, TintColour +0x5C, BulletTimeAffectsCloth +0x60, MeshEffect +0x68, ThemeChannelDesc +0x6C) + ObjectTransform +0x70
// (all in the shared headers; the flag is set through CEngineInternalPrimitiveBase::SetOverrideFadeDistance, an inline function of FableWin.pdb).
// Shape: the engine record is reached through an inline accessor (`mov ecx,[0x01436E98]` before the argument load); the chained
// store is written `ShadowMeshInfo = MeshInfo = ...` (MeshInfo stored first); the counted copy keeps the old pointer in a local with
// the release on the pointee; the scale is re-read from the member as the matrix argument.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEMESHEFFECT
#define FABLE_RETAIL_CENGINEPRIMITIVESTATICMESH_PASS22
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CMatrix3x4.h"
#include "engine/CRightHandedSet.h"
#include "engine/CEnginePrimitiveStaticMesh.h"
class C3DMeshInfo;
class CEnginePrimitiveSimulationInfo;

// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); the bank at +0x10 is MeshBanks[0] (FableWin.pdb inline
// PeekMeshBank, engine/CEngineResourceManager.h _PEEKMESHBANK) and the lookup Ego_r.pdb CMeshDataBank::PeekStaticMesh 0x00A24280
// (engine/CMeshDataBank.h _PEEKSTATICANIMATED). Were a local CMeshDataBank model and the SEngineResources / g_pEngineResources stand-in.
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKSTATICANIMATED
#include "engine/CEngineResourceManager.h"
#include "engine/CMeshDataBank.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETOVERRIDEFADEDISTANCE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
class C3DBoundingBox;
class C3DBoundingSphere;
class CEngineCamera;
#include "engine/CEngineInternalPrimitiveStaticMesh.h"

void CEngineInternalPrimitiveStaticMesh::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitiveStaticMesh& mesh = static_cast<const CEnginePrimitiveStaticMesh&>(primitive);
    EnginePrimitiveFlags = flags;
    ShadowMeshInfo = MeshInfo = NEngineInternal::GPResourceManager->PeekMeshBank((EMeshBankNo)0)->PeekStaticMesh(mesh.MeshIndex);
    Scale = mesh.Size * 0.01f;
    Alpha = mesh.Alpha;
    TintColour = mesh.TintColour;
    BulletTimeAffectsCloth = mesh.BulletTimeAffectsCloth;
    MeshEffect = mesh.MeshEffect;
    ThemeChannelDesc = mesh.ThemeChannelDesc;
    CalcObjectMatrix(ObjectTransform, mesh.WorldPos, mesh.RightHandedSet, Scale);
    SetFadeDistanceWithGamePrimitiveDefaults(mesh.FadeStart);
    SetOverrideFadeDistance(true);
}
