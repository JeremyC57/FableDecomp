// NCreatureMode::CModeCreatureIsProjectile::Alloc(CThing& thing) -- the mode registry factory: a new CModeCreatureIsProjectile for `thing` (operator new(0x88) 0x00BFEA1A,
//   null-checked, then the constructor 0x008D7D60), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeCreatureIsProjectile@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073A190, 34 bytes: push esi ; push 0x88 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeCreatureIsProjectile::CModeCreatureIsProjectile(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeCreatureIsProjectile@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeCreatureIsProjectile@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x008D7D60.
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeCreatureIsProjectile has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeCreatureIsProjectile@NCreatureMode@@ : CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE),
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeCreatureIsProjectile : public CModeStandBase {
public:
    CModeCreatureIsProjectile(CThing& thing);     // 0x008D7D60
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x88 - sizeof(CModeStandBase)];   // sizeof(CModeCreatureIsProjectile) = 0x88
};
CTCCreatureModeManager::CModeBase* __fastcall CModeCreatureIsProjectile::Alloc(CThing& thing)
{
    return new CModeCreatureIsProjectile(thing);
}
}