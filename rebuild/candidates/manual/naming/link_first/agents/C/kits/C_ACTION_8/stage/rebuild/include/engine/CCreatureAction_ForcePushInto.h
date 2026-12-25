#ifndef FABLE_ENGINE_CCREATUREACTION_FORCEPUSHINTO_H
#define FABLE_ENGINE_CCREATUREACTION_FORCEPUSHINTO_H
// Hand-written (agent BEH47, 2026-12-07, run uON2; the landing beh46 ruling 2 form): gen_class_headers.py emitted no header for this class. The polymorphic
// retail class, opt-in only. Retail vftable 0x012783D4 (RTTI .?AVCCreatureAction_ForcePushInto@@ : CCombatActionBase); the declared slots are this class's
// overrides (ghidra_out/labels_rtti_port.tsv names them at their addresses, PDB spelling); every other slot stays the base's.
// Member: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) bool OnlyHitEnemies at Ego_r +0x12c (sizeof 0x130), the first byte after CCombatActionBase (Ego_r
// 0x12c, retail 0x114), so retail +0x114; retail operator new 0x118 (0x0090A558) = sizeof (the bool and 3 tail bytes).
// Needs (defined by the including row, above its first #include): the CCombatActionBase / CCreatureActionBase model macros the sibling action headers need.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCREATUREACTION_FORCEPUSHINTO_VIRTUAL_MODEL
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_ForcePushInto : public CCombatActionBase {
#ifdef FABLE_RETAIL_CCREATUREACTION_FORCEPUSHINTO_CONSTRUCTORS
public:
    // Opt-in (account C, 2026-12-25), off by default: constructors as in Ego_r.pdb and FableWin.pdb. Declarations only.
    CCreatureAction_ForcePushInto(CThingCreatureBase& creature);   // 0x008ADFE0
#endif
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008AE2F0 ?Clone@CCreatureAction_ForcePushInto@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B9FF0 ?Initialise@CCreatureAction_ForcePushInto@@UAEXXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_FORCEPUSHINTO_INLINE_CTOR
    // FableWin.pdb only (one PDB; 0x02B46010) ??0CCreatureAction_ForcePushInto@@QAE@AAVCThingCreatureBase@@_N@Z (public; two parameters, so user-declared).
    // Inline: retail expands it in CCombatSequence_WillForcePush::OnCreate (0x0090A58D: base ctor 0x00858030 with priority 150 and a zeroed CSoundPair,
    // then the vtable 0x012783D4 and OnlyHitEnemies). Needs engine/CSoundPair.h and FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR.
    CCreatureAction_ForcePushInto(CThingCreatureBase& creature, bool only_hit_enemies) : CCombatActionBase(creature, 150, CSoundPair()), OnlyHitEnemies(only_hit_enemies) { }
#endif
protected:
    bool OnlyHitEnemies;                                                  // +0x114 (Ego_r +0x12c)
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CCreatureAction_ForcePushInto) == 0x118);
#endif // FABLE_RETAIL_CCREATUREACTION_FORCEPUSHINTO_VIRTUAL_MODEL
#endif // FABLE_ENGINE_CCREATUREACTION_FORCEPUSHINTO_H
