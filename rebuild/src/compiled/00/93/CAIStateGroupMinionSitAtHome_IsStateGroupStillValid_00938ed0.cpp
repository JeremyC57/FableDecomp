// Leaf: ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtHome@@MBE_NXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtHome@@QAEDXZ; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128B6C4 slot 14 = 0x00938ED0.
//   The pad model had no vptr: the empty local base gets a never-called virtual v00 (vptr at +0, not `this`+4) and the pad shrinks by 4 (f3c stays +0x3c);
//   protected virtual const, returns bool through `if (...) return true; return false;` (retail cmp/setle al; a bool expression return emits setle cl).
#include "rebuild_abi.h"
class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
class CAIStateGroupBase { protected:   // engine/CAIStateGroupBase.h flattens the vptr: the getter only
    virtual void v00();   // respell: the vptr belongs to the base (retail CAIStateGroupBase is polymorphic); never called here
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
};
struct CAIStateGroup_MinionSitAtHome : public CAIStateGroupBase { char p[0x3c - 4]; int f3c; protected: virtual bool IsStateGroupStillValid() const; };   // the vptr (+0x00) takes 4 bytes of the pad
bool CAIStateGroup_MinionSitAtHome::IsStateGroupStillValid() const { GetWorld(); int b=CWorld::GetFrame(); if (b <= this->f3c) return true; return false; }   // the if form gives retail's cmp / setle al (a bool expression return does not)
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtHome@@MBE_NXZ); evidence: RTTI vtable slot + PDB name set.
