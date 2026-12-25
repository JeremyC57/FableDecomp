#ifndef FABLE_ENGINE_CCREATUREACTION_TALK_H
#define FABLE_ENGINE_CCREATUREACTION_TALK_H
// CCreatureAction_Talk (new header, agent BEH5, 2026-12-06; HEADER_REQUESTS of DEF / DEF2 for the CWorld::EA* rows). Ego_r.pdb LF_CLASS CCreatureAction_Talk:
//   public CCreatureActionBase; ctor, the overrides and the private members as listed there (attrs public / public virtual / private);
//   destructor, copy ctor and operator= compiler-generated (Ego_r attrs `compiler-generated`), so none is declared here.
// Retail: vftable 0x012599E4 (RTTI CCreatureAction_Talk), slot 0 the deleting dtor 0x0062E0B0; sizeof 0xB0 = Clone's `push 0B0h` (Ego_r 0xBC: its
//   CCreatureActionBase is 0xB4 against retail's 0xA8, the STLport containers). Needs the retail CCreatureActionBase model
//   (FABLE_RETAIL_CCREATUREACTIONBASE) and engine/CCreatureActionBase.h first.
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE
#include "rebuild_abi.h"
#include "engine/CCreatureActionBase.h"
class CThing;
class CThingCreatureBase;
#include "engine/CIntelligentPointer.h"
class CCreatureAction_Talk : public CCreatureActionBase {
#ifdef FABLE_RETAIL_CCREATUREACTION_TALK_CONSTRUCTORS
public:
    // Opt-in (account C, 2026-12-25), off by default: constructors as in Ego_r.pdb and FableWin.pdb. Declarations only.
    CCreatureAction_Talk(const CCreatureAction_Talk& other);   // 0x0062F330
#endif
public:
    CCreatureAction_Talk(CThingCreatureBase& creature, CThing& talk_to_thing);   // 0x0062E020 ??0CCreatureAction_Talk@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (Ego_r + FableWin)
    virtual void PerformAction();                                               // 0x00846660 slot 3 ?PerformAction@CCreatureAction_Talk@@UAEXXZ (Ego_r + FableWin)
    virtual CCreatureActionBase* Clone() const;                                 // 0x0062F300 slot 11 ?Clone@CCreatureAction_Talk@@UBEPAVCCreatureActionBase@@XZ (Ego_r + FableWin; new 0xB0)
private:
    CIntelligentPointer<CThing> PTalkToThing;                                   // +0xA8 (Ego_r +180 over its 0xB4 base)
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CCreatureAction_Talk) == 0xb0);
#endif // FABLE_RETAIL_CCREATUREACTIONBASE
#endif // FABLE_ENGINE_CCREATUREACTION_TALK_H
