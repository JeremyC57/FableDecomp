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
//   .?AVCModeHoverNormal@NCreatureMode@@ : NCreatureMode::CModeHoverBase@0 : CTCCreatureModeManager::CModeBase); CModeHoverBase has no header either and is
//   declared here on the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS) with its ctor only.
//   Declared: the ctor, the GetType override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
// Unit (agent BEH64): lands with or after the ctor respell of row 0x00744040 in run uHN, which until then defines the old spelling.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeHoverBase : public CTCCreatureModeManager::CModeBase {
public:
    CModeHoverBase(CThing& thing);                                       // 0x008EAC40
private:
    unsigned char Members[0x40 - sizeof(CTCCreatureModeManager::CModeBase)];
};
class CModeHoverNormal : public CModeHoverBase {
public:
    CModeHoverNormal(CThing& thing);                                     // 0x00744040
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x4C - 0x40];                                  // sizeof(CModeHoverNormal) = 0x4C
};
CTCCreatureModeManager::CModeBase* __fastcall CModeHoverNormal::Alloc(CThing& thing)
{
    return new CModeHoverNormal(thing);
}
}