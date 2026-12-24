#pragma optimize("s", on)   // this module is compiled for size: ~CAIStateGroupBase stays a call
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"                    // ~CAIStateGroupBase 0x008FD288
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
class CThing;
class CThingCreatureBase;
class CAIStateGroup_NymphFloatAround : public CAIStateGroupBase {
public:
    CIntelligentPointer<CThingCreatureBase> PEnemy;         // +0x14
    CIntelligentPointer<CThing>             LimboEffect;    // +0x1c
};

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CAIStateGroup_NymphFloatAround* object)
{
    object->CAIStateGroup_NymphFloatAround::~CAIStateGroup_NymphFloatAround();
}
