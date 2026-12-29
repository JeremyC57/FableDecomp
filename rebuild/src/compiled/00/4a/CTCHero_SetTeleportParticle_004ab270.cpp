// CTCHero::SetTeleportParticle(CThing&) -- sets PTeleportParticle (+0x30) to the particle through a temporary CIntelligentPointer<CThing>
// Leaf: ?SetTeleportParticle@CTCHero@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AB270, oracle length 71 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; lea ecx,[esp+4] ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+10h] ; push eax ; lea ecx,[esp+8] ; mov dword ptr [esp+8],offset CIntelligentPointer<CThing>::`vftable' ; call SetPItem ; lea ecx,[esp+4] ; call GetPItem ; push eax ; lea ecx,[esi+0x30] ; call SetPItem ; lea ecx,[esp+4] ; call ~CBaseIntelligentPointer ; pop esi ; add esp,8 ; ret 4
// A stack CIntelligentPointer<CThing> (8 bytes: vtable 0x01238C6C from rtti-vtables.tsv + item; constructed by the
// inlined default ctor over CBaseIntelligentPointer() @ 0x00A01B10) is pointed at the argument
// with SetPItem @ 0x00A01B90, read back with GetPItem @ 0x00A01B50 into the member pointer at
// +0x30, and destroyed @ 0x00A01C10.
// One of 17 bodies of this shape.
// Name and signature: Ego_r.pdb and FableWin.pdb. The class and its member come from the shared header.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE_MEMBER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CTCHero.h"

void CTCHero::SetTeleportParticle(CThing& particle)
{
    PTeleportParticle = &particle;
}
