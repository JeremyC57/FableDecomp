// NCreatureMode::CModeDragonGetHit::Alloc(CThing& thing) -- the mode registry factory: a new CModeDragonGetHit for `thing` (operator new(0x80) 0x00BFEA1A,
//   null-checked, then the constructor 0x007419B0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeDragonGetHit@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742F50, 34 bytes: push esi ; push 0x80 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeDragonGetHit::CModeDragonGetHit(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeDragonGetHit@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeDragonGetHit@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x007419B0 (leaf ??0CModeDragonGetHit).
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeDragonGetHit has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeDragonGetHit@NCreatureMode@@ : CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE),
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeDragonGetHit : public CModeStandBase {
public:
    CModeDragonGetHit(CThing& thing);             // 0x007419B0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x80 - sizeof(CModeStandBase)];   // sizeof(CModeDragonGetHit) = 0x80
};
CTCCreatureModeManager::CModeBase* __fastcall CModeDragonGetHit::Alloc(CThing& thing)
{
    return new CModeDragonGetHit(thing);
}
}