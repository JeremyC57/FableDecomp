#ifndef FABLE_ENGINE_CCREATUREACTION_WHISPERSOMMERSAULTFORWARD_H
#define FABLE_ENGINE_CCREATUREACTION_WHISPERSOMMERSAULTFORWARD_H
#include "engine/CCombatActionBase.h"
// Both donor PDBs and retail RTTI identify CCombatActionBase and the Landed flag.
class CCreatureAction_WhisperSommersaultForward : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_WHISPERSOMMERSAULTFORWARD
    // Opt-in (account C, 2026-12-25), off by default: the virtual functions of the PDB class records; the class table then has retail's whole list. Declarations only.
    virtual CCreatureActionBase* Clone() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToFaceTarget() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual void PerformAction();
#endif
    CCreatureAction_WhisperSommersaultForward(CThingCreatureBase& creature, CThingCreatureBase& enemy);
private:
    bool Landed;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CCreatureAction_WhisperSommersaultForward) == 0x118);
#endif
