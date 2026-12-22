// CActiveEntityScript<NScript::CPersonalScript_GlobalThingsScript>::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CActiveEntityScript<T>
//   (~CActiveEntityScriptBase expanded: Entity +0x48, PEntityScript +0x34, then ~CSpawnedFuncBase), then operator delete on flag bit 0
// Leaf: ??_G?$CActiveEntityScript@VCPersonalScript_GlobalThingsScript@NScript@@@@UAEPAXI@Z
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 + FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY (defined in the included owner): this ??_G expands the implicit ~CActiveEntityScriptBase (Entity +0x48, PEntityScript +0x34, call ~CSpawnedFuncBase 0x00CDD4C0) as retail does;
//   the flag and value of the 85 landed siblings (NF424 round 4; measured there: 17 to 19 fail, 20 to 40 match). It stands for an unidentified build setting of the script units.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE1250, 48 bytes, thiscall, `ret 4`; slot 0 of the RTTI-less vftable 0x012C3578.
// Identity: slot 4 of the same vftable is the landed SuspendableProcess of this instance (0x00CE11B0); the name is in Ego_d.pdb, and FableWin.pdb lists the vector form ??_E of the same destructor; the table is stored only
//   in the owner below, CEntityScriptBinding<T>::CreateActiveEntityScript 0x00CE0EF0.
// TU: VC7.1 emits this pick-any COMDAT beside ??_7 in the unit that stores the vptr: the owner, included with no code of its own.
#include "../src/compiled/00/ce/CEntityScriptBinding_CreateActiveEntityScript_00ce0ef0.cpp"
