#pragma optimize("s", on)   // this module is compiled for size: ~CAIStateGroupBase stays a call
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"                    // ~CAIStateGroupBase 0x008FD288
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"                    // ~vector<CIntelligentPointer<CThing> > 0x004406D0
class CThing;
class CThingCreatureBase;
class CAIStateGroup_ScorpionKing : public CAIStateGroupBase {
public:
    CIntelligentPointer<CThing> PArenaCentre;               // +0x14
    std::vector<CIntelligentPointer<CThing> > TrapThings;   // +0x1c
    bool bIsRangeAttack;                                    // +0x28
    long ChargeCount;                                       // +0x2c
    CIntelligentPointer<CThingCreatureBase> PEnemy;         // +0x30
    long EnemyKnockDownFrame;                               // +0x38
    float HealthAtLastTailStrike;                           // +0x3c
};

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CAIStateGroup_ScorpionKing* object)
{
    object->CAIStateGroup_ScorpionKing::~CAIStateGroup_ScorpionKing();
}
