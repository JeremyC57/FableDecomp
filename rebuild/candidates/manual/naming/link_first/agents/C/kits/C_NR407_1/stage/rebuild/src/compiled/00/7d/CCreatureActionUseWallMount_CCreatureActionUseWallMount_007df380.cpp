// CCreatureAction_UseWallMount::~CCreatureAction_UseWallMount() -- the implicit destructor: PObjectToUse (+0xA8), then the base CCreatureActionBase by tail jump
// Leaf: ??1CCreatureAction_UseWallMount@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DF380, 22 bytes.
// Name: FableWin.pdb (one PDB); both PDBs mark the destructor as the compiler's.
// Callees: ~CBaseIntelligentPointer 0x00A01C10, ~CCreatureActionBase 0x00693EF0.
// TU: thin row: the compiler writes this function in the unit of CTCWallMountEffects::FrameUpdate 0x007DF770, which destroys its temporary action with it (call 0x007DF85B).
#include "../src/compiled/00/7d/CTCWallMountEffects_FrameUpdate_007df770.cpp"
