// engine/CScriptGameResourceObjectScriptedThingBaseSlots.h: the virtual functions of CScriptGameResourceObjectScriptedThingBase in slot order, for a row that must keep a class model of its own
// (retail expands other copies of the constructor or destructor there). Same declarations as engine/CScriptGameResourceObjectScriptedThingBase.h; a row states no slot itself.
// Use: inside the class body, after `public:`; no include guard, it is included once per range:
//     #define FABLE_SLOT_FIRST 7
//     #define FABLE_SLOT_LAST 20
//     #include "engine/CScriptGameResourceObjectScriptedThingBaseSlots.h"
// Before the class: #include "engine/fable_slot_types.h".
#if FABLE_SLOT_FIRST <= 1 && 1 <= FABLE_SLOT_LAST
    protected: virtual void Validate() const; public:  // slot 1  0x007E72C0
#endif
#if FABLE_SLOT_FIRST <= 2 && 2 <= FABLE_SLOT_LAST
    virtual void SummonerLightningOrbAttackTarget(const CScriptThing&);  // slot 2  0x007E72D0
#endif
#if FABLE_SLOT_FIRST <= 3 && 3 <= FABLE_SLOT_LAST
    virtual void FireProjectileWeaponAtTarget(const CScriptThing&);  // slot 3  0x007E72E0
#endif
#if FABLE_SLOT_FIRST <= 4 && 4 <= FABLE_SLOT_LAST
    virtual void MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool);  // slot 4  0x007E72F0
#endif
#if FABLE_SLOT_FIRST <= 5 && 5 <= FABLE_SLOT_LAST
    virtual void MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool);  // slot 5  0x007E7300
#endif
#if FABLE_SLOT_FIRST <= 6 && 6 <= FABLE_SLOT_LAST
    virtual void FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool);  // slot 6  0x007E7310
#endif
#if FABLE_SLOT_FIRST <= 7 && 7 <= FABLE_SLOT_LAST
    virtual void FollowThing(const CScriptThing&, float, bool);  // slot 7  0x007E7320
#endif
#if FABLE_SLOT_FIRST <= 8 && 8 <= FABLE_SLOT_LAST
    virtual void StopFollowingThing(const CScriptThing&);  // slot 8  0x007E7330
#endif
#if FABLE_SLOT_FIRST <= 9 && 9 <= FABLE_SLOT_LAST
    virtual bool IsFollowActionRunning(const CScriptThing&) const;  // slot 9  0x007E7340
#endif
#if FABLE_SLOT_FIRST <= 10 && 10 <= FABLE_SLOT_LAST
    virtual void ClearCommands();  // slot 10  0x007E7360
#endif
#if FABLE_SLOT_FIRST <= 11 && 11 <= FABLE_SLOT_LAST
    virtual void WaitWhilePerformingTasks();  // slot 11  0x007E7370
#endif
#if FABLE_SLOT_FIRST <= 12 && 12 <= FABLE_SLOT_LAST
    virtual CScriptThing GetScriptThing() const;  // slot 12  0x007E7490
#endif
#if FABLE_SLOT_FIRST <= 14 && 14 <= FABLE_SLOT_LAST
    virtual void Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool);  // slot 14  0x007E7380
#endif
#if FABLE_SLOT_FIRST <= 13 && 13 <= FABLE_SLOT_LAST
    virtual void Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool);  // slot 13  0x007E7390
#endif
#if FABLE_SLOT_FIRST <= 15 && 15 <= FABLE_SLOT_LAST
    virtual void AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&, const CCharString&, bool, bool);  // slot 15  0x007E73A0
#endif
#if FABLE_SLOT_FIRST <= 16 && 16 <= FABLE_SLOT_LAST
    virtual void Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*);  // slot 16  0x007E73B0
#endif
#if FABLE_SLOT_FIRST <= 17 && 17 <= FABLE_SLOT_LAST
    virtual void PerformExpression(const CScriptThing&, const CCharString&);  // slot 17  0x007E73C0
#endif
#if FABLE_SLOT_FIRST <= 18 && 18 <= FABLE_SLOT_LAST
    virtual void PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool);  // slot 18  0x007E73D0
#endif
#if FABLE_SLOT_FIRST <= 19 && 19 <= FABLE_SLOT_LAST
    virtual void PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool);  // slot 19  0x007E73E0
#endif
#if FABLE_SLOT_FIRST <= 20 && 20 <= FABLE_SLOT_LAST
    virtual void PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool);  // slot 20  0x007E73F0
#endif
#if FABLE_SLOT_FIRST <= 21 && 21 <= FABLE_SLOT_LAST
    virtual void ClearAllActions();  // slot 21  0x007E7400
#endif
#if FABLE_SLOT_FIRST <= 22 && 22 <= FABLE_SLOT_LAST
    virtual void ClearAllActionsIncludingLoopingAnimations();  // slot 22  0x007E7410
#endif
#if FABLE_SLOT_FIRST <= 23 && 23 <= FABLE_SLOT_LAST
    virtual void MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool);  // slot 23  0x007E7420
#endif
#if FABLE_SLOT_FIRST <= 24 && 24 <= FABLE_SLOT_LAST
    virtual void DropGenericBox();  // slot 24  0x007E7430
#endif
#if FABLE_SLOT_FIRST <= 25 && 25 <= FABLE_SLOT_LAST
    virtual void UnsheatheWeapons();  // slot 25  0x007E7440
#endif
#if FABLE_SLOT_FIRST <= 26 && 26 <= FABLE_SLOT_LAST
    virtual bool IsPerformingScriptTask() const;  // slot 26  0x007E7450
#endif
#if FABLE_SLOT_FIRST <= 27 && 27 <= FABLE_SLOT_LAST
    virtual bool IsFollowingThing() const;  // slot 27  0x007E7460
#endif
#if FABLE_SLOT_FIRST <= 28 && 28 <= FABLE_SLOT_LAST
    virtual void WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&);  // slot 28  0x007E7470
#endif
#if FABLE_SLOT_FIRST <= 29 && 29 <= FABLE_SLOT_LAST
    virtual void Wait(float);  // slot 29  0x007E7480
#endif
#undef FABLE_SLOT_FIRST
#undef FABLE_SLOT_LAST
