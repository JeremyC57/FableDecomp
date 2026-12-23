#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEBASE_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEBASE_H
// New header (agentC25, row 0x007EF200): Ego_r.pdb CTCCarriedActionUseBase, 20 bytes (struct_layouts_egor.tsv: no members of its
// own), the base of the carried-item action-use components (CTCCarriedActionUseLamp / Show / Expression ...). It derives the
// shared CTCActionUseBase (20 bytes; its OnActionUse slot 28 0x007EAB90 is the one the carried classes call as their base).
#include "engine/CTCActionUseBase.h"
class CThing; enum ETCInterfaceType;
class CTCCarriedActionUseBase : public CTCActionUseBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCCarriedActionUseBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnActionUseInHand(CThing &);
private:
};
FABLE_STATIC_ASSERT(sizeof(CTCCarriedActionUseBase) == 20);
#endif
