// Leaf: ?PeekNavigatorPosition2D@CGroundNavigatorExternalInterface@@UBE?AVC2DVector@@XZ
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CGroundNavigatorExternalInterface.h"


struct Navigator {
    char pad0[0x0c];   // 0x00
    C2DVector pos;     // 0x0c
};

class CThingCreatureBase { public:
    char pad0[0x60];   // 0x00
    Navigator* nav;    // 0x60
};

class C2DVector CGroundNavigatorExternalInterface::PeekNavigatorPosition2D() const
{
    return this->Creature->nav->pos;
}
