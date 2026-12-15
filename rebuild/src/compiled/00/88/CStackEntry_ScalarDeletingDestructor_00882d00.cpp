// NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry::`scalar deleting destructor'(unsigned int) -- restores the entry vtable, frees the object when bit 0 of the flag is set, returns this
// Leaf: ??_GCRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00882D00, 31 bytes (`ret 4`).
// Identity: RTTI names the class of vftable 0x01278050 NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry, and slot 0 of that vftable is this function
//   (rebuild/manifest/rtti-vtables.tsv); Ego_r.pdb / FableWin.pdb list the nested entry classes in Screen_Effect_Priority_Stack.obj.
//   The empty derived destructor leaves only the base CStackEntry vtable store (0x01277FF0), as retail.
// TU (PLAN3 S2_SPS): the compiler-generated deleting destructor of the shared header's class (engine/NScreenEffect_CScreenEffectPriorityStack.h,
//   FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL) is emitted as a pick-any COMDAT by the vptr-storing unit CScreenEffectPriorityStack::InsertRadialBlurEntry 0x00881690
//   (Screen_Effect_Priority_Stack.obj in Ego_r.pdb), included below with no code of its own (the Option S thin-row pattern for an RTTI deleting
//   destructor, EXTRA_RULES 2026-12-15); the global stand-in struct and its construction helper are withdrawn. The unit's copy is the one this row grades.
#include "../src/compiled/00/88/NScreenEffectCScreenEffectPriorityStack_InsertRadialBlurEntry_00881690.cpp"
