// NCreatureMode::CModeCarryingPlateStand::Alloc(CThing& thing) -- the mode registry factory: a new CModeCarryingPlateStand for `thing` (operator new(0x74) 0x00BFEA1A,
//   null-checked, then the constructor 0x0073FC10), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeCarryingPlateStand@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007426F0, 31 bytes: push esi ; push 0x74 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeCarryingPlateStand::CModeCarryingPlateStand(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeCarryingPlateStand@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the row 0x0073FC10 as respelled by run modeunits2 (agent BEH2).
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeCarryingPlateStand has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeCarryingPlateStand@NCreatureMode@@ : NCreatureMode::CModeCarryingStandBase@0 : CModeStandBase : CTCCreatureModeManager::CModeBase); CModeCarryingStandBase has no header and is declared here on the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE),
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
// Unit (agent BEH2): lands with or after the ctor respell of row 0x0073FC10 in runs/modeunits2 (UNITS.tsv), which until then defines the old spelling.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeCarryingStandBase : public CModeStandBase {
public:
    CModeCarryingStandBase(CThing& thing);                               // inline in retail (FableWin.pdb, one PDB)
};
class CModeCarryingPlateStand : public CModeCarryingStandBase {
public:
    CModeCarryingPlateStand(CThing& thing);          // 0x0073FC10
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x74 - sizeof(CModeCarryingStandBase)];   // sizeof(CModeCarryingPlateStand) = 0x74
};
CTCCreatureModeManager::CModeBase* __fastcall CModeCarryingPlateStand::Alloc(CThing& thing)
{
    return new CModeCarryingPlateStand(thing);
}
}