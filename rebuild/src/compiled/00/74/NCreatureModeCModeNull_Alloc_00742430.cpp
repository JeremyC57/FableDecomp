// NCreatureMode::CModeNull::Alloc(CThing& thing) -- the creature-mode factory: a new CModeNull(thing) (operator new(0x1C) 0x00BFEA1A, null-checked) with its
//   constructor inlined: CTCCreatureModeManager::CModeBase::CModeBase(CThing&) 0x0073EAC0, then the CModeNull vftable 0x01267588
// Leaf: ?Alloc@CModeNull@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742430, 44 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeNull@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound). FableWin: the user-declared
//   ??0CModeNull@NCreatureMode@@QAE@AAVCThing@@@Z, ?GetType@CModeNull@NCreatureMode@@UBEKXZ (vftable slot 1, 0x0073EB60), ??_E / ??1. sizeof 0x1C = CModeBase.
// Form: the landed CModeBasic::Alloc 0x00742460 (same shape: inline user-declared CThing& ctor over the out-of-line CModeBase ctor, own vftable); its preamble.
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

namespace NCreatureMode {
class CModeNull : public CTCCreatureModeManager::CModeBase {
public:
    CModeNull(CThing& thing) : CTCCreatureModeManager::CModeBase(thing) { }
    virtual unsigned long GetType() const;         // 0x0073EB60
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
};
CTCCreatureModeManager::CModeBase* __fastcall CModeNull::Alloc(CThing& thing)
{
    return new CModeNull(thing);
}
}