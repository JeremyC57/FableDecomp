// NCreatureMode::CModeSitChair::Alloc(CThing& thing) -- the mode registry factory: a new CModeSitChair for `thing` (operator new(0x40) 0x00BFEA1A,
//   null-checked, then the constructor 0x0073FEA0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeSitChair@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742750, 31 bytes: push esi ; push 0x40 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeSitChair::CModeSitChair(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeSitChair@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeSitChair@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x0073FEA0.
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeSitChair has no shared header, nor has its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeSitChair@NCreatureMode@@ : NCreatureMode::CModeSitBase@0 : CTCCreatureModeManager::CModeBase@0).
//   So the row declares that base in NCreatureMode on the containers-free view of the shared engine/CTCCreatureModeManager.h
//   (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS): its ctor ??0CModeSitBase@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; Ego_r.pdb layout
//   CModeSitBase 44 bytes = 0x2C) and opaque members. CModeSitChair: the ctor, the GetType override (CModeBase slot 1 is pure) and Alloc; own members opaque.
//   Nothing of either class is defined here. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeSitBase : public CTCCreatureModeManager::CModeBase {
public:
    CModeSitBase(CThing& thing);
private:
    unsigned char Members[0x2c - sizeof(CTCCreatureModeManager::CModeBase)];   // sizeof(CModeSitBase) = 0x2c
};
class CModeSitChair : public CModeSitBase {
public:
    CModeSitChair(CThing& thing);                 // 0x0073FEA0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x40 - sizeof(CModeSitBase)];   // sizeof(CModeSitChair) = 0x40
};
CTCCreatureModeManager::CModeBase* __fastcall CModeSitChair::Alloc(CThing& thing)
{
    return new CModeSitChair(thing);
}
}