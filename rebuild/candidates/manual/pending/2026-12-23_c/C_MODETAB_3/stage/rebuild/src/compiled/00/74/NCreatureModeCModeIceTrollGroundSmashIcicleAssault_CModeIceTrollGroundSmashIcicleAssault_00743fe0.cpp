// NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::~CModeIceTrollGroundSmashIcicleAssault() -- implicit ice-troll icicle-assault creature-mode destructor: destroy ViablePoints, Icicles, PDef, Filter and PTarget, then ~CModeStandBase
// Leaf: ??1CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743FE0, int3 padding before and after, thiscall, tail `jmp ~CModeStandBase` 0x0073D860.
// Identity (proven, two sources): (1) its sole caller is the scalar deleting destructor 0x00743FC0, slot 0 of vtable 0x01268774
//   (RTTI .?AVCModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@ : CModeStandBase : CModeBase); (2) Ego_r.pdb 0x00756A20 /
//   FableWin.pdb 0x024BAA60 ??1CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAE@XZ. No vtable store: compiler-generated.
//   The catalog label "CNewFrontendGameComponent::~CNewFrontendGameComponent" is wrong.
// Callees: free 0x00BFEA14 (ViablePoints storage), ~vector<CIcicleData> out of line (VC7.1 does not inline it, as retail; this TU's
//   COMDAT also matches 0x00743A90), CAnimFilterBase::~CAnimFilterBase inline (vptr store, CCharString Group dtor 0x0099EAE0),
//   ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10 (PTarget), ??1CModeStandBase@@UAE@XZ 0x0073D860 (tail; RTTI .?AVCModeStandBase@@, global, and both PDBs spell it so).
// Unit (account C, 2026-12-25): the file of the constructor 0x00743BE0, whose object emits the class table and with it this function (no code of its own).
#include "../src/compiled/00/74/NCreatureModeCModeIceTrollGroundSmashIcicleAssault_CModeIceTrollGroundSmashIcicleAssault_00743be0.cpp"
