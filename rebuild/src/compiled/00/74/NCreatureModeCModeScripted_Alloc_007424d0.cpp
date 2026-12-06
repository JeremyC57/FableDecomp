// NCreatureMode::CModeScripted::Alloc(CThing& thing) -- the mode registry factory: a new CModeScripted for `thing` (operator new(0x74) 0x00BFEA1A,
//   null-checked, then the constructor 0x0073EE30), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeScripted@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007424D0, 31 bytes: push esi ; push 0x74 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeScripted::CModeScripted(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeScripted@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeScripted@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x0073EE30.
// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): CModeScripted has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeScripted@NCreatureMode@@ : CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE),
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
// Unit (round three): lands together with the respelled ctor row 0x0073EE30 (../payload_relanded.json), which until then defined
//   ??0CModeScripted@@QAE@PAVCThing@@@Z.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeScripted : public CModeStandBase {
public:
    CModeScripted(CThing& thing);                 // 0x0073EE30
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x74 - sizeof(CModeStandBase)];   // sizeof(CModeScripted) = 0x74
};
CTCCreatureModeManager::CModeBase* __fastcall CModeScripted::Alloc(CThing& thing)
{
    return new CModeScripted(thing);
}
}