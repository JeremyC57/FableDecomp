// NCreatureMode::CModeHoverNormal::Alloc(CThing& thing) -- the mode registry factory: a new CModeHoverNormal for `thing` (operator new(0x4C) 0x00BFEA1A,
//   null-checked, then the constructor 0x00744040), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeHoverNormal@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744250, 31 bytes: push esi ; push 0x4c ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeHoverNormal::CModeHoverNormal(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb 0x00756E50 + FableWin.pdb 0x024C0420 ?Alloc@CModeHoverNormal@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
//   (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed, binding line).
//   Constructor ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r 0x00756C70 + FableWin 0x024C04B0; user-declared public), the row 0x00744040 as
//   respelt by run uHN (agent BEH64).
// Model (the 0x007426F0 Alloc form): CModeHoverNormal has no shared header; it derives from its RTTI direct base (rtti_bases.tsv
//   .?AVCModeHoverNormal@NCreatureMode@@ : NCreatureMode::CModeHoverBase@0 : CTCCreatureModeManager::CModeBase).
//   Declared as the landed constructor row 0x00744040 declares it, plus Alloc (sizeof 0x4C: Filter +0x40). No cast: CModeBase is at offset 0.
// Re-port (agent DEF65, run hover3; PRIORITY beh71): the row-local CModeHoverBase (ctor + opaque members on the containers-free CModeBase view) replaced
//   by the shared engine/NCreatureMode_CModeHoverBase.h. Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CANIMFILTER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
namespace NCreatureMode {
class CModeHoverNormal : public CModeHoverBase {                         // the landed 0x00744040 declaration
public:
    CModeHoverNormal(CThing& thing);                                     // 0x00744040
    virtual unsigned long GetType() const;                               // 0x007440C0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007440D0
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);   // 0x00744250
protected:
    virtual CCharString GetAnimPrefix() const;                           // 0x007440E0
    virtual EAnimUpdateMode GetAnimUpdateType() const;                   // 0x00744100
    virtual CCharString GetEffectName() const;                           // 0x00744110
private:
    CAnimFilterOfGroup Filter;                                           // +0x40
};
CTCCreatureModeManager::CModeBase* __fastcall CModeHoverNormal::Alloc(CThing& thing)
{
    return new CModeHoverNormal(thing);
}
}