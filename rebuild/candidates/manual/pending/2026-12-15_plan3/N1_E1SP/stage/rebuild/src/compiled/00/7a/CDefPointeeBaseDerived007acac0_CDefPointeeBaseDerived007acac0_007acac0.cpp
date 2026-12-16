// CAIScratchpadDef::~CAIScratchpadDef() -- the implicit destructor: the four CCharString members (+0x90, +0x8C, +0x6C, +0x64; ~CCharString 0x0099EAE0),
//   then the inline CDefPointeeBase destructor (vftable 0x01230BA0) and its base 0x009FC550 as a tail jump.
// Leaf: ??1CAIScratchpadDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007ACAC0, 55 bytes; its only caller is the deleting destructor 0x007ACAA0 (slot 0 of the vftable 0x0126D014).
// Identity (one PDB public): FableWin.pdb Debug tc_ai_scratchpad.obj proc 53 ??1CAIScratchpadDef@@UAE@XZ (Ego_r inlines it into its ??_G). Both
//   PDBs' type records list ~CAIScratchpadDef `public virtual compiler-generated`, and retail RTTI ties the address to the class through its caller.
// Option S thin row: the destructor is compiler-generated, so VC7.1 emits it as a pick-any COMDAT in the unit that stores the vftable, the
//   constructor 0x007ABB30, byte- and relocation-equal to retail here; that unit is included below with no code of its own.
// Naming kit N1_E1SP: was ??1CDefPointeeBase_Derived_007acac0@@UAE@XZ, a placeholder class named by address (only this row defined or referenced it).
#include "../src/compiled/00/7a/CAIScratchpadDef_CAIScratchpadDef_007abb30.cpp"
