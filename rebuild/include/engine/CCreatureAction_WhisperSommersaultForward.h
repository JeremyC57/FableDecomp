#ifndef FABLE_ENGINE_CCREATUREACTION_WHISPERSOMMERSAULTFORWARD_H
#define FABLE_ENGINE_CCREATUREACTION_WHISPERSOMMERSAULTFORWARD_H
#include "engine/CCombatActionBase.h"
// Both donor PDBs and retail RTTI identify CCombatActionBase and the Landed flag.
class CCreatureAction_WhisperSommersaultForward : public CCombatActionBase {
public:
    CCreatureAction_WhisperSommersaultForward(CThingCreatureBase& creature, CThingCreatureBase& enemy);
private:
    bool Landed;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CCreatureAction_WhisperSommersaultForward) == 0x118);
#endif
