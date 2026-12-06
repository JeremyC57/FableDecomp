// NCreatureMode::CModeForcePushed::Alloc(CThing& thing) -- the mode registry factory: a new CModeForcePushed for `thing` (operator new(0x28) 0x00BFEA1A,
//   null-checked, then the constructor 0x007408F0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeForcePushed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742A60, 31 bytes: push esi ; push 0x28 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeForcePushed::CModeForcePushed(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeForcePushed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeForcePushed@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x007408F0.
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeForcePushed has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeForcePushed@NCreatureMode@@ : CTCCreatureModeManager::CModeBase@0) from the shared engine/CTCCreatureModeManager.h,
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
// Unit (round three): lands together with the respelled ctor row 0x007408F0 (../payload_relanded.json), which until then defined
//   ??0CModeForcePushed@@QAE@PAVCThing@@@Z.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeForcePushed : public CTCCreatureModeManager::CModeBase {
public:
    CModeForcePushed(CThing& thing);              // 0x007408F0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x28 - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeForcePushed) = 0x28
};
CTCCreatureModeManager::CModeBase* __fastcall CModeForcePushed::Alloc(CThing& thing)
{
    return new CModeForcePushed(thing);
}
}