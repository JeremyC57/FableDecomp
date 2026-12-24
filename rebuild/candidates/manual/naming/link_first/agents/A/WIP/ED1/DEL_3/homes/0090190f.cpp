#pragma optimize("s", on)   // this module is compiled for size: ~CAIStateGroupBase stays a call
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"                    // ~CAIStateGroupBase 0x008FD288
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
class CThing;
class CThingCreatureBase;
#pragma pack(push, 1)
class CAIStateGroup_Thunder : public CAIStateGroupBase {
public:
    CIntelligentPointer<CThing>             PArenaCentre;   // +0x14
    bool                                    bIsRangeAttack; // +0x1c
    CIntelligentPointer<CThingCreatureBase> PTargetThing;   // +0x1d
    unsigned char _pad_0x25[0x3];
    long                                    HitCount;       // +0x28
};
#pragma pack(pop)

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CAIStateGroup_Thunder* object)
{
    object->CAIStateGroup_Thunder::~CAIStateGroup_Thunder();
}
