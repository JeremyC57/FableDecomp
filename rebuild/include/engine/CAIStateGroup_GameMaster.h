#ifndef FABLE_ENGINE_CAISTATEGROUP_GAMEMASTER_H
#define FABLE_ENGINE_CAISTATEGROUP_GAMEMASTER_H
// New header (agent BEH11, 2026-12-06; T3 beh9rs1-R522-7 port of row 0x0094C7B0 OnActivate: rs1 had given the row-local pad struct a vptr).
// Retail class: RTTI .?AVCAIStateGroup_GameMaster@@ : CAIStateGroup_GoToPub (engine/CAIStateGroup_GoToPub.h retail branch), vftable
// 0x0128BFC4, 16 slots (tools/vfs.py): slots 0-13 the GoToPub layout (0x0128BEC4, 14 slots) with this class's overrides at 2, 3, 10-13, and two
// new protected virtuals at 14 (GetSeat 0x0094CB40) and 15 (ChooseAction 0x0094C7D0). Every declared spelling is in Ego_r.pdb + FableWin.pdb
// (protected `MAE`; OfferPlayerAGame protected non-virtual `IAE`; Alloc `SI`). Members: Ego_r.pdb (struct_layouts_egor.tsv, sizeof 0xB0)
// TimeNextReactToPlayer +0xA8, WasAllowedToFollowPlayer +0xAC. No ctor is declared (the landed ctor row 0x0090032F; the Alloc 0x009025C7
// decides its form by R1 when it is authored). Declarations only.
// Needs (defined by the including row, above its first #include): FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS,
// FABLE_RETAIL_CINTELLIGENTPOINTER, FABLE_RETAIL_CAISTATEGROUP_GOTOPUB.
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_GoToPub.h"
class CWorld; class CThingAICreature;
class CAIStateGroup_GameMaster : public CAIStateGroup_GoToPub {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x009025C7 ?Alloc@CAIStateGroup_GameMaster@@SIPAVCAIStateGroupBase@@XZ
protected:
    virtual void OnActivate();                                          // slot 2  0x0094C7B0 ?OnActivate@CAIStateGroup_GameMaster@@MAEXXZ
    virtual bool InitCreaturePosition();                                // slot 3  0x0094C850 ?InitCreaturePosition@CAIStateGroup_GameMaster@@MAE_NXZ
    virtual void OnReplace();                                           // slot 10 0x0094CA80 ?OnReplace@CAIStateGroup_GameMaster@@MAEXXZ
    virtual bool IsRunnable();                                          // slot 11 0x0094C900 ?IsRunnable@CAIStateGroup_GameMaster@@MAE_NXZ
    virtual void Update();                                              // slot 12 0x0094D020 ?Update@CAIStateGroup_GameMaster@@MAEXXZ
    virtual void InitStateGroup(const CWorld& world, CThingAICreature& creature);   // slot 13 0x0094C7E0 ?InitStateGroup@CAIStateGroup_GameMaster@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
    virtual bool GetSeat();                                             // slot 14 0x0094CB40 ?GetSeat@CAIStateGroup_GameMaster@@MAE_NXZ
    virtual bool ChooseAction();                                        // slot 15 0x0094C7D0 ?ChooseAction@CAIStateGroup_GameMaster@@MAE_NXZ
    bool OfferPlayerAGame();                                            // 0x0094CE60 ?OfferPlayerAGame@CAIStateGroup_GameMaster@@IAE_NXZ
    long TimeNextReactToPlayer;                                         // +0xa8 Ego_r.pdb
    bool WasAllowedToFollowPlayer;                                      // +0xac Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_GameMaster) == 0xb0);
#endif // FABLE_ENGINE_CAISTATEGROUP_GAMEMASTER_H
