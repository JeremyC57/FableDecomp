// NCreatureMode::CModeDazed::Alloc(CThing& thing) -- the mode registry factory: a new CModeDazed for `thing` (operator new(0x84) 0x00BFEA1A,
//   null-checked, then the constructor 0x00740250), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeDazed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742820, 34 bytes: push esi ; push 0x84 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeDazed::CModeDazed(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeDazed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeDazed@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x00740250.
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeDazed has no shared header, nor has its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeDazed@NCreatureMode@@ : NCreatureMode::CModeOutOfActionBase@0 : CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0).
//   So the row declares that base in NCreatureMode on the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE), over the containers-free view of
//   engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS): its ctor ??0CModeOutOfActionBase@NCreatureMode@@QAE@AAVCThing@@@Z (FableWin.pdb,
//   one PDB; Ego_r.pdb layout CModeOutOfActionBase 120 bytes; the landed ctor row 0x00740250 packs it to the same retail 0x78) and opaque members.
//   CModeDazed: the ctor, the GetType override (CModeBase slot 1 is pure) and Alloc; own members opaque. Nothing of either class is defined here.
//   No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeOutOfActionBase : public CModeStandBase {
public:
    CModeOutOfActionBase(CThing& thing);
private:
    unsigned char Members[0x78 - sizeof(CModeStandBase)];   // sizeof(CModeOutOfActionBase) = 0x78
};
class CModeDazed : public CModeOutOfActionBase {
public:
    CModeDazed(CThing& thing);                    // 0x00740250
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x84 - sizeof(CModeOutOfActionBase)];   // sizeof(CModeDazed) = 0x84
};
CTCCreatureModeManager::CModeBase* __fastcall CModeDazed::Alloc(CThing& thing)
{
    return new CModeDazed(thing);
}
}