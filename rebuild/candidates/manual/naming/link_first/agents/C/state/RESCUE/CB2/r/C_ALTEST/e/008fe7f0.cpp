// Leaf: ??0CAIStateGroup_BanditPlot@@QAE@XZ
// CAIStateGroup_BanditPlot::Alloc() -- the AI state-group factory: new CAIStateGroup_BanditPlot (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_BanditPlot vftable 0x0128ADB4
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901CD3, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BanditPlot@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_BanditPlot) (Ego_r.pdb, header assert); vftable 0x0128ADB4 (RTTI .?AVCAIStateGroup_BanditPlot@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_BanditPlot's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_BanditPlot` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupBanditPlot_PutWeaponAway_008fe802.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLOT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLAYDICE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_BanditPlot.h"


#pragma optimize("",on)
namespace {
void* ReferenceConstructor() { return new CAIStateGroup_BanditPlot; }   // Fidelity: scaffolding, not retail; unused: a use of the constructor in speed mode
}
#pragma optimize("s",on)
