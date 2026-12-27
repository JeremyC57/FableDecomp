// Leaf: ??1CPhysicsState@NCameraModes@@QAE@XZ
// NCameraModes::CPhysicsState::~CPhysicsState() -- destroys the two lists IncidentalAttractors (+0x28) and Attractors (+0x24).
// Source: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have the name; both class records hold the two members and mark the destructor as
//   written by the compiler. ~CBase (0x0056E0E0) expands the same body for its members LookAt and GoTo.
// Shape: the second list is destroyed by a call of ~_List_base (0x0056CF20), the first by a jump to it
// (this+0x28, then this+0x24).
// TU: thin row of 0x0056E0E0, whose object makes this function. No code of its own.
#include "../src/compiled/00/56/NCameraModesCBase_CBase_0056e0e0.cpp"
