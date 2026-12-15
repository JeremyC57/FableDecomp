// Leaf: ??0CRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@QAE@ABU012@@Z
// NScreenEffect::CScreenEffectPriorityStack::CRadialBlurEntry::CRadialBlurEntry(const CRadialBlurEntry& other) -- copy constructor: stack-entry base, blur parameters, position parameters
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00882C90, length 104 bytes. No callees. Name: Ego_r.pdb 0x008C3390 / FableWin.pdb 0x02A588C0.
// Vtables: base CStackEntry 0x01277FF0, CRadialBlurEntry 0x01278050 (rtti-vtables.tsv, both stored here).
// Layout: engine/NScreenEffect_CScreenEffectPriorityStack.h FULL (Ego_r.pdb): CStackEntry {vptr, curdurationcount +4, durationcount +8,
//   fadingout +0xc}; CRadialBlurEntry adds CEnvironmentSpellEffectInterface::CRadialBlurParams param +0x10 (48 bytes) and
//   CRadialBlurPositionParams posparam +0x40 (32 bytes).
// Shape: the base is copied inline (base vtable store, two dwords and the byte), the derived vtable store follows; the all-POD param
//   copies as `rep movsd` x12, posparam memberwise (C3DVector has a user copy constructor, so it is copied dword by dword).
// TU (PLAN3 G08, finding G07-1): both PDBs list this constructor in Screen_Effect_Priority_Stack.obj with InsertRadialBlurEntry 0x00881690,
//   whose landed source defined it out of line as well: two strong definitions (LNK2005). This row is an Option S thin row of that
//   unit (owner 0x00881690), included below with no code of its own; the owner defines it once, after InsertRadialBlurEntry, in retail
//   address order. Its former local model (CRadialBlurParams / CRadialBlurPositionParams in NScreenEffect, `v00` virtuals) is gone.
#include "../src/compiled/00/88/NScreenEffectCScreenEffectPriorityStack_InsertRadialBlurEntry_00881690.cpp"
