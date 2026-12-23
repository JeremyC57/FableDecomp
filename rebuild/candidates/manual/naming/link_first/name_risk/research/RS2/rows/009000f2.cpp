// CAIStateGroup_WanderAroundShops::`scalar deleting destructor' (free __fastcall stand-in, unchanged leaf) -- the implicit ~CAIStateGroup_WanderAroundShops, then
//   operator delete when bit 0 of flags is set; returns this.
// Flags: /O2 /Oy /W3 /Os
// NF471 (T3 nf303 0x008FD288, callee-only respell, ruling r470a): the call at +3 (retail 0x009000F5 -> 0x0090010E) now names the real implicit
//   destructor ??1CAIStateGroup_WanderAroundShops@@UAE@XZ on the shared retail class (engine/CAIStateGroup_WanderAroundShops.h, the r470e retail opt-in FABLE_RETAIL_CAISTATEGROUP_WANDERAROUNDSHOPS on CAIStateGroup_WorkBase<CAIStateGroupBase> (retail RTTI 0x0128BE4C); Ego_r / FableWin type records flag
//   ~CAIStateGroup_WanderAroundShops compiler-generated), not the free stand-in CAIStateGroup_WanderAroundShops_Destruct. VC7.1 emits that destructor here as a
//   pick-any COMDAT byte- and relocation-equal to retail 0x0090010E (PrettyThing +0x1c, Shop +0x14, then ~CAIStateGroupBase 0x008FD288).
// Kit N1_E1FIX (Fallback B, coordinator ruling): N1_E1C made this row a thin row of the 0x009000BC ctor unit, whose local model declares
//   ~CAIStateGroup_WanderAroundShops out of line, so after N1_E1C no landed object defined 0x0090010E's implicit destructor (the census at
//   be1e7e2ca5: 0x0090010E DIFFER). Route A (port 0x009000BC onto the shared header so it emits the destructor) stops: that unit's /Os
//   copy of ??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z (28 B, `pop ecx`), reached through slot 0 of the CIntelligentPointer vftable its
//   ctor stores, differs from retail 0x004A9710 (30 B, `add esp,4`, another TU's /O2 copy) only by optimisation mode, and no booking shape
//   clears a reached copy that grades NEQ (T3 n1_e1fix 0x009000F2). This restores the pre-N1_E1C translation unit (b7a294abd6^), with the
//   `#pragma optimize("s", on)` replaced by the catalog /Os flag N1_E1C set (the objects are comdat_cmp IDENTICAL for the leaf and the ??1).
// Leaf: ??_GCAIStateGroup_WanderAroundShops@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_WanderAroundShops_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
// TU: written by the compiler with the class table; thin row of 0x009000BC (Option S, the 0x004FB310 form).
#include "../src/compiled/00/90/CAIStateGroupWanderAroundShops_CAIStateGroupWanderAroundShops_009000bc.cpp"
