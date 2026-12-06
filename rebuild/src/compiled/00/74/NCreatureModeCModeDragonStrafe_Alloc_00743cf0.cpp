// NCreatureMode::CModeDragonStrafe::Alloc(CThing& thing) -- the mode registry factory: a new CModeDragonStrafe for `thing` (operator new(0x58) 0x00BFEA1A,
//   null-checked, then the constructor 0x007438A0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeDragonStrafe@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743CF0, 31 bytes: push esi ; push 0x58 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeDragonStrafe::CModeDragonStrafe(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeDragonStrafe@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x007438A0.
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeDragonStrafe has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeDragonStrafe@NCreatureMode@@ : NCreatureMode::CModeDragonFlyingBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared
//   engine/NCreatureMode_CModeDragonFlyingBase.h (sizeof 0x38 asserted there). Declared: the ctor, the GetType override (CModeBase slot 1 is pure) and Alloc;
//   own members opaque. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/NCreatureMode_CModeDragonFlyingBase.h"
namespace NCreatureMode {
class CModeDragonStrafe : public CModeDragonFlyingBase {
public:
    CModeDragonStrafe(CThing& thing);             // 0x007438A0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x58 - sizeof(CModeDragonFlyingBase)];   // sizeof(CModeDragonStrafe) = 0x58
};
CTCCreatureModeManager::CModeBase* __fastcall CModeDragonStrafe::Alloc(CThing& thing)
{
    return new CModeDragonStrafe(thing);
}
}