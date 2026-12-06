// NCreatureMode::CModeDrained::Alloc(CThing& thing) -- the mode registry factory: a new CModeDrained for `thing` (operator new(0x80) 0x00BFEA1A,
//   null-checked, then the constructor 0x007413C0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeDrained@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742C10, 34 bytes: push esi ; push 0x80 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeDrained::CModeDrained(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeDrained@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the row 0x007413C0 as respelled by run modeunits2 (agent BEH2).
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeDrained has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeDrained@NCreatureMode@@ : CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE),
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
// Unit (agent BEH2): lands with or after the ctor respell of row 0x007413C0 in runs/modeunits2 (UNITS.tsv), which until then defines the old spelling.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeDrained : public CModeStandBase {
public:
    CModeDrained(CThing& thing);          // 0x007413C0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x80 - sizeof(CModeStandBase)];   // sizeof(CModeDrained) = 0x80
};
CTCCreatureModeManager::CModeBase* __fastcall CModeDrained::Alloc(CThing& thing)
{
    return new CModeDrained(thing);
}
}