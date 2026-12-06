// Leaf: ?OnActivate@CAIStateGroup_GameMaster@@MAEXXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?OnActivate@CAIStateGroup_GameMaster@@QAEXXZ; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128BFC4 slot 2 = 0x0094C7B0.
//   The local pad model had no vptr: it now takes the first 4 pad bytes (`char p[4]` dropped), so every member keeps its offset; protected virtual.
#include "rebuild_abi.h"
struct D { char p[0x1c9]; unsigned char f1c9; };
struct A { char p[0x18]; D* f18; };
struct CAIStateGroup_GameMaster { A* PBrain; char pac[0xac-8]; unsigned char WasAllowedToFollowPlayer; protected: virtual void OnActivate(); };   // the vptr (+0x00) replaces the old 4-byte pad
void CAIStateGroup_GameMaster::OnActivate(){ this->WasAllowedToFollowPlayer = (unsigned char)(this->PBrain->f18->f1c9 & 1); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?OnActivate@CAIStateGroup_GameMaster@@MAEXXZ); evidence: RTTI vtable slot + PDB name set.
