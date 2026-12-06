// NCreatureMode::CModeRockTrollVulnerable::Alloc(CThing& thing) -- the mode registry factory: a new CModeRockTrollVulnerable for `thing` (operator new(0x34) 0x00BFEA1A,
//   null-checked, then the constructor 0x008D7DE0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeRockTrollVulnerable@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073A1D0, 31 bytes: push esi ; push 0x34 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeRockTrollVulnerable::CModeRockTrollVulnerable(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeRockTrollVulnerable@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeRockTrollVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x008D7DE0 (leaf CModeRockTrollVulnerable).
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeRockTrollVulnerable has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeRockTrollVulnerable@NCreatureMode@@ : CTCCreatureModeManager::CModeBase@0) from the shared engine/CTCCreatureModeManager.h,
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeRockTrollVulnerable : public CTCCreatureModeManager::CModeBase {
public:
    CModeRockTrollVulnerable(CThing& thing);      // 0x008D7DE0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x34 - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeRockTrollVulnerable) = 0x34
};
CTCCreatureModeManager::CModeBase* __fastcall CModeRockTrollVulnerable::Alloc(CThing& thing)
{
    return new CModeRockTrollVulnerable(thing);
}
}