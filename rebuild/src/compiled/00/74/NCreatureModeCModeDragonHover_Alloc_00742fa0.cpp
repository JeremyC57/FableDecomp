// Leaf: ?Alloc@CModeDragonHover@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// NCreatureMode::CModeDragonHover::Alloc(CThing&) -- factory: operator new(0x80), then the out-of-line constructor @ 0x00741B60 with the incoming CThing& (its last vtable store is CModeDragonHover's)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00742FA0, oracle length 34 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x80 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; mov ecx,eax ; call CModeDragonHover::CModeDragonHover(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CModeDragonHover) = 0x80, null-checks the block and runs the constructor @ 0x00741B60 on it
// with the incoming thing (ecx). Naming: Ego_r + FableWin ?Alloc@CModeDragonHover@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z;
// the registry at 0x0073B130 calls it by that name. The sibling factory is 0x0073A540 (CModeDragonFireBeam).
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"      // CTCCreatureModeManager::CModeBase, the factory's PDB return type
class CThing;

namespace NCreatureMode {
class CModeDragonHover { public:
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0x80];       // sizeof(CModeDragonHover) = 0x80
    CModeDragonHover(CThing& owner);                   // 0x00741B60
};
}

CTCCreatureModeManager::CModeBase* __fastcall NCreatureMode::CModeDragonHover::Alloc(CThing& thing)
{
    return (CTCCreatureModeManager::CModeBase*)new CModeDragonHover(thing);
}
