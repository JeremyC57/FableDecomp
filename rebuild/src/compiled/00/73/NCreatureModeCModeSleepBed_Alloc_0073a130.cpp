// NCreatureMode::CModeSleepBed::Alloc(CThing& thing) -- the mode registry factory: a new CModeSleepBed for `thing` (operator new(0x34) 0x00BFEA1A,
//   null-checked, then the constructor 0x008D7CD0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeSleepBed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073A130, 31 bytes: push esi ; push 0x34 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeSleepBed::CModeSleepBed(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeSleepBed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x008D7CD0 (leaf ??0CModeSleepBed).
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeSleepBed has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeSleepBed@NCreatureMode@@ : CTCCreatureModeManager::CModeBase@0) from the shared engine/CTCCreatureModeManager.h,
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeSleepBed : public CTCCreatureModeManager::CModeBase {
public:
    CModeSleepBed(CThing& thing);                 // 0x008D7CD0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x34 - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeSleepBed) = 0x34
};
CTCCreatureModeManager::CModeBase* __fastcall CModeSleepBed::Alloc(CThing& thing)
{
    return new CModeSleepBed(thing);
}
}