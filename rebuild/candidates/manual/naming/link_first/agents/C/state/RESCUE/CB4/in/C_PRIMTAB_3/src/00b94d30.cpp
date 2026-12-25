// CEngineScene::AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags) -- register a primitive with the scene: an enabled persistent primitive
// that has a world bounding box (and of the flags 0x4001 only the first) goes into the scene map of its centre, with the length of its 2D diagonal as size; any other
// persistent primitive goes into the list of moving ones, and a non-persistent one gets a reference and goes into its own list
// Leaf: ?AddPrimitive@CEngineScene@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z
// Grade: RELOCATION_MATCH -- centre and extents are named 3D vectors built with the operator form ((Min + Max) * 0.5f, (Max - Min) * 0.5f). The PDBs' GetCenter gives
//   other code: it is called instead of expanded.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94D30, length 306 bytes (`ret 8`).
// Name: Ego_r.pdb and FableWin.pdb. Callees: slot 17 of the primitive, GetBoundingBoxWorldSpace; CEngineScene::GetMapAt 0x00B94BF0; CEngineSceneMap::AddPrimitive
//   0x00B93B30; CEngineInternalPrimitiveBase::AddToList 0x00B8FDF0. 0.5f @ 0x0122F59C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ISPERSISTENT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SCENE_ADDPRIMITIVE
#define FABLE_RETAIL_CENGINESCENEMAP_ADDPRIMITIVE_CALL
#define FABLE_RETAIL_CENGINESCENE_GETMAPAT
#define FABLE_RETAIL_CENGINESCENE_ADDPRIMITIVE
#define FABLE_RETAIL_CENGINESCENE_UPDATESTATS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/C2DVector.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineSceneMap.h"
#include "engine/CEngineScene.h"

void CEngineScene::AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags)
{
    unsigned long layerMask = primitive.GetRenderLayerMask();
    C3DBoundingBox box;
    if (primitive.IsPersistent() && primitive.GetEnable() && (flags & 0x4001) == 1 && primitive.GetBoundingBoxWorldSpace(box)) {
        C3DVector centre = (box.PeekMinCoord() + box.PeekMaxCoord()) * 0.5f;
        C3DVector extents = (box.PeekMaxCoord() - box.PeekMinCoord()) * 0.5f;
        GetMapAt(C2DVector(centre.X, centre.Y)).AddPrimitive(primitive, C2DVector(centre.X, centre.Y), (float)sqrt(extents.X * extents.X + extents.Y * extents.Y) * 2.0f);
        MapsRenderLayerMask |= layerMask;
        ++UpdateStats.StaticPrimitivesAdded;
        return;
    }
    if (primitive.IsPersistent()) {
        primitive.AddToList(&FirstMovingPrimitive);
        ++UpdateStats.MovingPrimitivesAdded;
    } else {
        primitive.AddRef();
        primitive.AddToList(&FirstNonPersistentPrimitive);
        ++UpdateStats.NonPersistentPrimitives;
    }
}
