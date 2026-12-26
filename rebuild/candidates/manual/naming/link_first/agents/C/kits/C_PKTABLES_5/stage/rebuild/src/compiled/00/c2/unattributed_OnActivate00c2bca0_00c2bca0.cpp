// CInstanceRegistry::Update() -- sends a CEmitterDeactivateVisitor over the list m_byKey
// Leaf: ?Update@CInstanceRegistry@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?OnActivate@CActivator_00c2bca0@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2BCA0, oracle length 65 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov dword ptr [esp],offset CParam_012b44b0::`vftable' ; mov eax,[ecx+0x34] ; add ecx,0x34 ; lea edx,[esp] ; push edx ; mov dword ptr [esp+10h],0 ; call [eax+0x28] ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret
// Built with C++ exceptions enabled (/EHsc). A 4-byte parameter object holding only its vtable
// (0x012B44B0; inline constructor, empty inline destructor that gives the frame EH state 0) is
// passed by address to virtual slot 10 of the polymorphic member embedded at +0x34. The
// manifest label is propagated; class names are placeholders. One of 10 bodies.
#include "libpk/CResourceRegistry.h"
#define FABLE_RETAIL_EMITTER_DEACTIVATE_DTOR_DECL
#include "libpk/CEmitterVisitors.h"

CEmitterDeactivateVisitor::~CEmitterDeactivateVisitor()  // 0x00C2BEE0
{
}

void CInstanceRegistry::Update()
{
    CEmitterDeactivateVisitor visitor;
    m_byKey.ForEach(&visitor);
}
