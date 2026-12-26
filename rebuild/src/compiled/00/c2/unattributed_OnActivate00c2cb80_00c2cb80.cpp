// CSoundAtmos::UpdateChannels() -- sends a CAtmosChannelUpdateVisitor over the list m_channels
// Leaf: ?UpdateChannels@CSoundAtmos@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?OnActivate@CActivator_00c2cb80@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2CB80, oracle length 65 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov dword ptr [esp],offset CAtmosChannelUpdateVisitor::`vftable' ; mov eax,[ecx+0x8] ; add ecx,0x8 ; lea edx,[esp] ; push edx ; mov dword ptr [esp+10h],0 ; call [eax+0x28] ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret
// Built with C++ exceptions enabled (/EHsc). A 4-byte parameter object holding only its vtable
// (0x012B4664; inline constructor, empty inline destructor that gives the frame EH state 0) is
// passed by address to virtual slot 10 of the polymorphic member embedded at +0x8. The
// manifest label is propagated; the class names are descriptive. One of 10 bodies.
#include "libpk/CSoundAtmos.h"
#include "libpk/CAtmosVisitors.h"

CAtmosChannelUpdateVisitor::~CAtmosChannelUpdateVisitor()  // 0x00C2CD40
{
}

void CSoundAtmos::UpdateChannels()
{
    CAtmosChannelUpdateVisitor visitor;
    m_channels.ForEach(&visitor);
}
