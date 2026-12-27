#if defined(FABLE_RETAIL_MINION_MOTHER_PROTECT_PASS33) && !defined(FABLE_ENGINE_MINION_MOTHER_PROTECT_H)
#define FABLE_ENGINE_MINION_MOTHER_PROTECT_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;

// Ego_r class layout, 28 bytes. IsRunnable overrides inherited slot 11.
class CAIStateGroup_MinionMotherProtectFamily : public CAIStateGroupBase {
public:
    virtual bool IsRunnable();
private:
    CIntelligentPointer<const CThingCreatureBase> PEnemy;
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionMotherProtectFamily) == 0x1c);
#endif
