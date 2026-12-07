// CAIStateGroup_ScriptingBase<CAIStateGroupBase>::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor:
//   the implicit ~CAIStateGroup_ScriptingBase (which ends in ~CAIStateGroupBase 0x008FD288), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_G?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FEA25, 28 bytes, thiscall, `ret 4`; vftable 0x0128B044 slot 0.
// Identity (agent BEH63, the PerformAction unit): slot 0 of retail vftable 0x0128B044 (RTTI .?AV?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@);
//   ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424). Ego_r.pdb lists ??_E?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@UAEPAXI@Z
//   and ??1?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@UAE@XZ (inlined here). Was ?CAIStateGroup_ScriptingBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z
//   (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_G?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores
//   the vptr: the template ctor 0x008FE95B, included below with no code of its own (the NF467 / nf424 ctor-owned unit form).
#include "../src/compiled/00/8f/CAIStateGroupScriptingBase_CAIStateGroupScriptingBase_008fe95b.cpp"
