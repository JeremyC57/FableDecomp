// CControlsDef::~CControlsDef() -- the destructor the compiler makes: frees the list of controls and the map of the sub-definitions, then the base destructor
// Thin row of 0x00432180: CControlsDef::Alloc, which creates the definition and so makes the compiler write its class table.
// Leaf: ??1CControlsDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004304A0, 49 bytes, thiscall; one call, at 0x00430483 in the deleting destructor 0x00430480. Class table stored: 0x01230BA0
// (RTTI: CDefPointeeBase). Callees: free 0x00BFEA14, CResource::~CResource 0x009FC550 (tail jump).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "../src/compiled/00/43/CControlsDef_Alloc_00432180.cpp"
