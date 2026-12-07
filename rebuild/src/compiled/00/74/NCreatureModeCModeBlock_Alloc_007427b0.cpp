// NCreatureMode::CModeBlock::Alloc(CThing& thing) -- the creature-mode factory: a new CModeBlock(thing) (operator new(0x20) 0x00BFEA1A, null-checked) with its
//   constructor inlined: CTCCreatureModeManager::CModeBase::CModeBase(CThing&) 0x0073EAC0, the CModeBlock vftable 0x01267C3C, then PCreature (+0x1C) = 0
// Leaf: ?Alloc@CModeBlock@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007427B0, 51 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeBlock@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound). Ego_r + FableWin: the
//   user-declared ??0CModeBlock@NCreatureMode@@QAE@AAVCThing@@@Z and the overrides GetType / AnimUpdate / FrameUpdate / GetAnimFilter / OnActivate /
//   OnDeactivate (each the landed self of its vftable slot 1-6, agree_pdb); Ego_r layout: sizeof 0x20, CThingCreatureBase* PCreature +0x1C.
// Form: the landed CModeBasic::Alloc 0x00742460 and this agent's CModeNull::Alloc 0x00742430 (preamble + the CModeBase virtual list).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS   // the 12-slot CModeBase virtual list (0x012673CC), so the emitted CModeNull table is retail's length
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"

class CThingCreatureBase;
namespace NCreatureMode {
class CModeBlock : public CTCCreatureModeManager::CModeBase {
public:
    CModeBlock(CThing& thing) : CTCCreatureModeManager::CModeBase(thing), PCreature(0) { }
    virtual unsigned long GetType() const;                                   // slot 1, 0x00740130
    virtual void AnimUpdate(CAnimateThing& animation);                      // slot 2, 0x008D8DD0
    virtual void FrameUpdate();                                             // slot 3, 0x008D8EA0
    virtual const CAnimFilterBase& GetAnimFilter() const;                   // slot 4, 0x008D6610
    virtual void OnActivate();                                              // slot 5, 0x008D8CE0
    virtual void OnDeactivate();                                            // slot 6, 0x008D6D70
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    CThingCreatureBase* PCreature;                                          // +0x1C
};
CTCCreatureModeManager::CModeBase* __fastcall CModeBlock::Alloc(CThing& thing)
{
    return new CModeBlock(thing);
}
}