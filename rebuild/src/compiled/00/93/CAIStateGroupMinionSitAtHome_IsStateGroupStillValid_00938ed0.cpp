// Leaf: ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtHome@@MBE_NXZ
// Retail: Fable.exe @ 0x00938ED0 (push esi ; mov esi,ecx ; call CAIStateGroupBase::GetWorld ; call CWorld::GetFrame ; cmp eax,[esi+0x3c] ;
//   setle al ; pop esi ; ret). Ego_r.pdb + FableWin.pdb spelling, retail vftable 0x0128B6C4 slot 14 = 0x00938ED0 (protected virtual const).
// Port (agent BEH11, T3 beh9rs1-R522-7): rs1 had given the row-local pad struct a vptr and its empty local base a made-up virtual v00 (R522-7:
//   a port, not a rename). The row now takes the class from the new shared header engine/CAIStateGroup_MinionSitAtHome.h (the model the landed
//   Alloc 0x009021F9 declared: polymorphic through CAIStateGroup_MinionSitOnSeatBase / CAIStateGroupBase, Ego_r.pdb FrameToStopSitting +0x3C),
//   CAIStateGroupBase::GetWorld (0x008FCFC0, Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ) from the base header's _GOTOBED_WORLD
//   opt-in and CWorld::GetFrame (0x0049D870) from engine/CWorld.h; the row-local classes and the made-up v00 are gone. Body as rs1's (the if form
//   gives retail's cmp / setle al; a bool expression return emits setle cl).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MinionSitAtHome.h"
bool CAIStateGroup_MinionSitAtHome::IsStateGroupStillValid() const { GetWorld(); int b=CWorld::GetFrame(); if (b <= this->FrameToStopSitting) return true; return false; }
