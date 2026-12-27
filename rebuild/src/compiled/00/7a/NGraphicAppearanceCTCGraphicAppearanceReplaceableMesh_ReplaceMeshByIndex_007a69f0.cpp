// NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::ReplaceMeshByIndex(unsigned long index) -- the mesh of that index becomes the main graphic and the physics
//   mesh, and the thing is told
// Leaf: ?ReplaceMeshByIndex@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A69F0, 183 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCGraphicAppearance::SetAsChanged 0x004BF9E0, CVectorMap::LowerBound 0x0040F020, CTCPhysicsBase::SetPhysicsMeshInfoFromGraphic 0x006B08E0,
//   CThing::SendMessageW 0x004C7820.
// Class tables: CMessageOnMeshReplaced 0x0126CB54, CMessageBase 0x012398F8.
// Unit: the file also has the constructor of the message, 0x007A6650, which is written in the class and which nothing in Fable.exe calls, and its deleting destructor
//   0x007A6BE0.
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH
#define FABLE_RETAIL_CTCREPLACEABLEMESH_PASS22
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#define FABLE_RETAIL_CENGINEGRAPHIC
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCREPLACEABLEMESH_REPLACEMESHBYINDEX
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_LIGHTINGCHANNEL
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETPHYSICSMESHINFOFROMGRAPHIC
#define FABLE_RETAIL_CTHING_SENDMESSAGEW
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "fable_string.h"
#include "engine/NTCMessages_CMessageOnMeshReplaced.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceReplaceableMesh.h"
#include "engine/CTCPhysicsBase.h"

namespace NGraphicAppearance {

void CTCGraphicAppearanceReplaceableMesh::ReplaceMeshByIndex(unsigned long index)
{
    MeshIndex = index;
    Replaced = true;
    const CEngineGraphic& mesh = PDef->Meshes.Vector[index];
    ParentThing->GetTCGraphicAppearance()->SetMainGraphic(mesh);
    ParentThing->GetTCGraphicAppearance()->SetAsChanged(4);
    CTCPhysicsBase* physics;
    ParentThing->GetTC(TCI_PHYSICS, &physics);
    physics->SetPhysicsMeshInfoFromGraphic(mesh);
    ParentThing->SendMessageW(NTCMessages::CMessageOnMeshReplaced());
}

}
