#ifndef FABLE_ENGINE_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT_H
#define FABLE_ENGINE_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT_H
// CCreatureAction_BriarRoseInvulnerableTeleport : CCombatActionBase (Ego_r.pdb / FableWin.pdb ?Initialise@CCreatureAction_BriarRoseInvulnerableTeleport@@UAEXXZ,
// retail 0x008C1F70; the enemy handle at +0x114). Needs FABLE_RETAIL_CCREATUREACTIONBASE and FABLE_RETAIL_CINTELLIGENTPOINTER. Declarations only.
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CCreatureAction_BriarRoseInvulnerableTeleport : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT
    // Opt-in (account C, 2026-12-25), off by default: virtual functions of the PDB class records; the class table then has retail's whole list. Declarations only.
    virtual CCreatureActionBase* Clone() const;
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT_CONSTRUCTORS
public:
    // Opt-in (account C, 2026-12-25), off by default: constructors as in Ego_r.pdb and FableWin.pdb. Declarations only.
    CCreatureAction_BriarRoseInvulnerableTeleport(CThingCreatureBase& creature, CThingCreatureBase& enemy);   // 0x008E8C50
    CCreatureAction_BriarRoseInvulnerableTeleport(const CCreatureAction_BriarRoseInvulnerableTeleport& other);   // 0x008E8DE0
#endif
public:
    virtual void Initialise();                                           // 0x008C1F70
protected:
    CIntelligentPointer<CThingCreatureBase> PEnemy;                      // +0x114
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CCreatureAction_BriarRoseInvulnerableTeleport) == 0x11c);
#endif
