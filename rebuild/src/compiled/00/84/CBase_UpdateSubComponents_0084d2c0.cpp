// Leaf: ?UpdateSubComponents@CBase@NCameraModes@@UAEXXZ
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#include "engine/NCameraModes_Types.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"
namespace NCameraModes {
void CBase::UpdateSubComponents()
{
    for (std::vector<CCountedPointer<CSubComponentBase> >::iterator it = SubComponents.begin();
         it != SubComponents.end(); ++it) {
        (*it)->FrameUpdate();
    }
}
}
