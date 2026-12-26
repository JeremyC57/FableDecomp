// PKCDeferredBank::UpdateAtmospheres() -- sends a CAtmosUpdateVisitor over the list m_atmospheres
// Leaf: ?UpdateAtmospheres@PKCDeferredBank@@QAEXXZ
// Naming (kit C_PKTABLES_6, 2026-12-25): the self was ?OnActivate@CActivator_00c14d80@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C14D80, oracle length 65 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov dword ptr [esp],offset CParam_012b283c::`vftable' ; mov eax,[ecx+0x10] ; add ecx,0x10 ; lea edx,[esp] ; push edx ; mov dword ptr [esp+10h],0 ; call [eax+0x28] ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret
// Built with C++ exceptions enabled (/EHsc). A 4-byte parameter object holding only its vtable
// (0x012B283C; inline constructor, empty inline destructor that gives the frame EH state 0) is
// passed by address to virtual slot 10 of the polymorphic member embedded at +0x10. The
// manifest label is propagated; class names are placeholders. One of 10 bodies.
#include "libpk/CSoundAtmos.h"
#include "libpk/CAtmosVisitors.h"

CAtmosUpdateVisitor::~CAtmosUpdateVisitor()  // 0x00C15100
{
}

void PKCDeferredBank::UpdateAtmospheres()
{
    CAtmosUpdateVisitor visitor;
    m_atmospheres.ForEach(&visitor);
}
