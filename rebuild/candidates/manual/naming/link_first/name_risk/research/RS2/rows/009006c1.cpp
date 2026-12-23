// CAIStateGroup_JackDragon::`scalar deleting destructor' (free __fastcall stand-in, unchanged leaf) -- the implicit ~CAIStateGroup_JackDragon, then
//   operator delete when bit 0 of flags is set; returns this.
// NF471 (T3 nf303 0x008FD288, callee-only respell, ruling r470a): the call at +3 (retail 0x009006C4 -> 0x009006DD) now names the real implicit
//   destructor ??1CAIStateGroup_JackDragon@@UAE@XZ on the shared retail class (engine/CAIStateGroup_JackDragon.h, its add-only members view
//   FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_MEMBERS_ONLY (r470d), which leaves the destructor implicit as both PDBs have it and skips the full
//   view's STLport include (/DEFAULTLIB:"libcp"); Ego_r / FableWin type records flag
//   ~CAIStateGroup_JackDragon compiler-generated), not the free stand-in CAIStateGroup_JackDragon_Destruct. VC7.1 emits that destructor here as a
//   pick-any COMDAT byte- and relocation-equal to retail 0x009006DD (seven CIntelligentPointer members +0x44 down to +0x14, then ~CAIStateGroupBase 0x008FD288).
// Leaf: ??_GCAIStateGroup_JackDragon@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_JackDragon_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
// TU: written by the compiler with the class table; thin row of 0x00900647 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/90/CAIStateGroupJackDragon_CAIStateGroupJackDragon_00900647.cpp"
