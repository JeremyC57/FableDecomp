// Leaf: ?UpdateInventoryAnim@CTCInventoryBase@NInventory@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_INVENTORY_ANIM_RHSETS_PASS33
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#include "engine/CRightHandedSet.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CInventoryDef.h"
#include "engine/CMainGameComponent.h"
extern const C3DVector g_XAxis;
extern const C3DVector g_YAxis;
extern const C3DVector g_ZAxis;

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::UpdateInventoryAnim()
{
    UpdateInventoryAnimXAxis();
    UpdateInventoryAnimZAxis();
    InventoryAnimLastXRotationAngle = InventoryAnimCurrentXRotationAngle;
    InventoryAnimLastRHSet = InventoryAnimCurrentRHSet;
    InventoryAnimLastYRotationAngle = InventoryAnimCurrentYRotationAngle;
    InventoryAnimLastZRotationAngle = InventoryAnimCurrentZRotationAngle;
    float x = InventoryAnimXRotationAngleGain /
        (CMainGameComponent::GetConstantFPS() * GetPDef()->InventoryAnimImageXRotationTime);
    float y = 1.0f /
        (CMainGameComponent::GetConstantFPS() * GetPDef()->InventoryAnimImageYRotationTime);
    float z = InventoryAnimZRotationAngleGain /
        (CMainGameComponent::GetConstantFPS() * GetPDef()->InventoryAnimImageZRotationTime);
    InventoryAnimCurrentRHSet.Rotate(g_XAxis, -x);
    InventoryAnimCurrentRHSet.Rotate(g_YAxis, -y);
    InventoryAnimCurrentRHSet.Rotate(g_ZAxis, -z);
    x += InventoryAnimCurrentXRotationAngle;
    InventoryAnimCurrentXRotationAngle = x;
    y += InventoryAnimCurrentYRotationAngle;
    InventoryAnimCurrentYRotationAngle = y;
    z += InventoryAnimCurrentZRotationAngle;
    InventoryAnimCurrentZRotationAngle = z;
    if (x > 1.0f) InventoryAnimCurrentXRotationAngle = x - 1.0f;
    if (y > 1.0f) InventoryAnimCurrentYRotationAngle = y - 1.0f;
    if (z > 1.0f) InventoryAnimCurrentZRotationAngle = z - 1.0f;
}
