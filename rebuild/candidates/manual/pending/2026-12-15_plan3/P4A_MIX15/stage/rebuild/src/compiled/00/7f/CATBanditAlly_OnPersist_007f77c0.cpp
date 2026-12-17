// CTCActivationReceptorBase::OnSerialise(CPersistContext&, bool) -- persists DeactivateAfterSetTime (+0x20, signed char) and FramesAfterActivationToDeactivate (+0x24, long) through two typed context transfers with zero defaults
// Leaf: ?OnSerialise@CTCActivationReceptorBase@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F77C0, oracle length 70 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ecx ; push esi ; push edi ; mov edi,[context] ; mov esi,ecx ; lea eax,[esp+0Bh] ; push eax ; lea ecx,[esi+0x20] ; push ecx ; push offset "DeactivateAfterSetTime" ; mov ecx,edi ; mov byte ptr [default],0 ; call Transfer_004045c0 ; lea edx,[default2] ; push edx ; add esi,0x24 ; push esi ; push offset "FramesAfterActivationToDeactivate" ; mov ecx,edi ; mov dword ptr [default2],0 ; call Transfer_004106f0 ; pop edi ; pop esi ; pop ecx ; ret 8
// Persist hook: two members are handed by reference to typed CPersistContext transfer helpers
// (@ 0x004045C0 and 0x004106F0, labels propagated) together with their names and a zero default
// built in a frame temporary (both defaults share the one frame slot: their lifetimes do not
// overlap). The second member's address is formed in place (`add esi,0x24 ; push esi`,
// GOTCHAS). The second argument is unused by this body. Member types follow the default's
// store width. One of 9 bodies of this shape.
// Identity (PLAN5 agent A, 2026-12-17): Ego_r.pdb / FableWin.pdb ?OnSerialise@CTCActivationReceptorBase@@MAEXAAVCPersistContext@@_N@Z (the
// PDB members DeactivateAfterSetTime +0x20 / FramesAfterActivationToDeactivate +0x24 are the two transferred fields); slot 1 of
// CTCActivationReceptorBase 0x01271F7C (and its Door / Relay / Chest tables), the override of CTCBase::OnSerialise 0x00686960. Was the made-up
// CAT_BanditAlly::OnPersist on a local pad model; now the shared header through its F1-H1 opt-in FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE.
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE
class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // 0x004045C0 Transfer<bool>, 0x004106F0 Transfer<unsigned long> (agentNF19: Ego_r/FableWin ??$Transfer@_N@.. / ??$Transfer@K@..)
};
#include "engine/CTCActivationReceptorBase.h"

void CTCActivationReceptorBase::OnSerialise(CPersistContext& context, bool)
{
    context.Transfer<bool>("DeactivateAfterSetTime", DeactivateAfterSetTime, false);
    context.Transfer<unsigned long>("FramesAfterActivationToDeactivate", FramesAfterActivationToDeactivate, 0);
}
