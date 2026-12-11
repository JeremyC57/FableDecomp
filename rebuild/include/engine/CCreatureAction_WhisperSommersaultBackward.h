#ifndef FABLE_ENGINE_CCREATUREACTION_WHISPERSOMMERSAULTBACKWARD_H
#define FABLE_ENGINE_CCREATUREACTION_WHISPERSOMMERSAULTBACKWARD_H
#include "engine/CCombatActionBase.h"
// Both donor PDBs and retail RTTI identify CCombatActionBase and the Landed flag.
class CCreatureAction_WhisperSommersaultBackward : public CCombatActionBase {
public:
    CCreatureAction_WhisperSommersaultBackward(CThingCreatureBase& creature, CThingCreatureBase& enemy);
private:
    bool Landed;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CCreatureAction_WhisperSommersaultBackward) == 0x118);
#endif
