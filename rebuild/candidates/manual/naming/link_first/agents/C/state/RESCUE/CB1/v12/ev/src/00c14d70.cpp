// CAtmosUpdateVisitor::Visit(CSoundAtmos* atmos) -- passes the frame on to the atmosphere
// Leaf: ?Visit@CAtmosUpdateVisitor@@UAEXPAVCSoundAtmos@@@Z
// Naming (kit C_PKTABLES_6, 2026-12-25): the self was ?sub_00c14d70@CClass_00c14d70@@UAEXPAUCObject_00c2cb80@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C14D70, oracle length 12 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov ecx,[esp+4] ; call CObject_00c2cb80::Method_00c2cb80 ; ret 4
// Virtual forwarder: the one argument becomes `this` of a __fastcall call @ 0x00C2CB80 with no
// further arguments; this object is not read. Callee names are kept from the manifest only when the
// label is unique. One of 11 bodies of this shape.
#include "libpk/CAtmosVisitors.h"
#include "libpk/CSoundAtmos.h"

void CAtmosUpdateVisitor::Visit(CSoundAtmos* atmos)
{
    atmos->UpdateChannels();
}
