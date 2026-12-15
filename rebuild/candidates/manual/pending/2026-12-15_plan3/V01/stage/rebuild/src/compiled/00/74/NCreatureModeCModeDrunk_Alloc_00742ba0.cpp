// NCreatureMode::CModeDrunk::Alloc(CThing& thing) -- the mode registry factory: a new CModeDrunk for `thing`, returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeDrunk@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00742BA0, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x74 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CModeDrunk::CModeDrunk ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CModeDrunk) = 0x74 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x00741110 on it with the
// argument, returning the new object (or null). One of 18 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Naming (PLAN3 kit V01): Ego_r.pdb / FableWin.pdb ?Alloc@CModeDrunk@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static
//   __fastcall), the spelling the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed) binds; the constructor is
//   ??0CModeDrunk@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb / FableWin.pdb), the landed row 0x00741110. Was the free stand-in
//   ?CModeDrunk_Alloc@@YIPAUCModeDrunk@@PAVCThing@@@Z on a global-scope CModeDrunk.
// Model (the NF462 form of the landed precedent 0x0073EBE0): CModeDrunk has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeDrunk@NCreatureMode@@ : CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared
//   engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE), over the containers-free view of engine/CTCCreatureModeManager.h. Declared: the
//   ctor, the GetType override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeDrunk : public CModeStandBase {
public:
    CModeDrunk(CThing& thing);               // 0x00741110
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x74 - sizeof(CModeStandBase)];   // sizeof(CModeDrunk) = 0x74
};
CTCCreatureModeManager::CModeBase* __fastcall CModeDrunk::Alloc(CThing& thing)
{
    return new CModeDrunk(thing);
}
}
