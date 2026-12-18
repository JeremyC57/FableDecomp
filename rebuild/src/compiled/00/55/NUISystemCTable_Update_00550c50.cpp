// NUISystem::CTable::Update(float) -- the CTable override: forwards to NUISystem::CChangingStateComponent::Update (0x0052C7E0), compiled as a tail call
// Leaf: ?Update@CTable@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00550C50, 5 bytes (`jmp rel32` to 0x0052C7E0). Virtual slot 1 of the NUISystem::CTable vtable 0x0124A224
//   (rebuild/manifest/rtti-vtables.tsv); the base body 0x0052C7E0 is slot 1 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Update@CTable@NUISystem@@UAEXM@Z; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c7e0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTABLE_FORWARDS
#include "engine/NUISystem_CTable.h"

void NUISystem::CTable::Update(float dt)
{
    NUISystem::CChangingStateComponent::Update(dt);
}
