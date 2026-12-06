// NCreatureMode::CModeSitFloor::Alloc(CThing& thing) -- the mode registry factory: a new CModeSitFloor for `thing` (operator new(0x38) 0x00BFEA1A,
//   null-checked, then the constructor 0x0073FF70), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeSitFloor@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742770, 31 bytes: push esi ; push 0x38 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeSitFloor::CModeSitFloor(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeSitFloor@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the row 0x0073FF70 as respelled by run modeunits2 (agent BEH2).
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeSitFloor has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeSitFloor@NCreatureMode@@ : NCreatureMode::CModeSitBase@0 : CTCCreatureModeManager::CModeBase); CModeSitBase has no header and is declared here as in the landed CModeSitChair::Alloc 0x00742750,
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
// Unit (agent BEH2): lands with or after the ctor respell of row 0x0073FF70 in runs/modeunits2 (UNITS.tsv), which until then defines the old spelling.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeSitBase : public CTCCreatureModeManager::CModeBase {
public:
    CModeSitBase(CThing& thing);                                         // 0x008D7CA0
private:
    unsigned char Members[0x2c - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeSitBase) = 0x2c
};
class CModeSitFloor : public CModeSitBase {
public:
    CModeSitFloor(CThing& thing);          // 0x0073FF70
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x38 - sizeof(CModeSitBase)];   // sizeof(CModeSitFloor) = 0x38
};
CTCCreatureModeManager::CModeBase* __fastcall CModeSitFloor::Alloc(CThing& thing)
{
    return new CModeSitFloor(thing);
}
}