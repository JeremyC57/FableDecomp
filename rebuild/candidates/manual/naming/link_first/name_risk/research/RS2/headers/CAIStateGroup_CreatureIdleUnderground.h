#ifndef FABLE_ENGINE_CAISTATEGROUP_CREATUREIDLEUNDERGROUND_H
#define FABLE_ENGINE_CAISTATEGROUP_CREATUREIDLEUNDERGROUND_H
// CAIStateGroup_CreatureIdleUnderground: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb. Includers define what engine/CAIStateGroupBase.h needs first.
#include "engine/CAIStateGroupBase.h"
class CAIStateGroup_CreatureIdleUnderground : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void Update();
public:
    virtual void OnActivate();
    virtual void OnReplace();

public:
};
#endif
