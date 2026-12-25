// CAtmosChannelUpdateVisitor::Visit(void* channel) -- passes the frame on to the channel
// Leaf: ?Visit@CAtmosChannelUpdateVisitor@@UAEXPAX@Z
// Naming (kit C_PKTABLES_6, 2026-12-25): the self was ?sub_00c2c740@CClass_00c2c740@@UAEXPAUCObject_00c38550@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2C740, oracle length 12 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov ecx,[esp+4] ; call CSoundAtmosChannel::Update ; ret 4
// Virtual forwarder: the one argument becomes `this` of a __fastcall call @ 0x00C38550 with no
// further arguments; this object is not read. Callee names are kept from the manifest only when the
// label is unique. One of 11 bodies of this shape.
#include "libpk/CAtmosVisitors.h"

struct CSoundAtmosChannel { void Update(); };          // 0x00C38550

void CAtmosChannelUpdateVisitor::Visit(void* channel)
{
    static_cast<CSoundAtmosChannel*>(channel)->Update();
}
