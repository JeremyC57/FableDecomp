#ifndef FABLE_ENGINE_CTCCREATUREITEMLEVITATIONBASE_H
#define FABLE_ENGINE_CTCCREATUREITEMLEVITATIONBASE_H
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
enum ETCInterfaceType;
class CTCCreatureItemLevitationBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    enum ELevitationLeaves { LEVITATION_HERO_PICK_UP_FEED_BACK, LEVITATION_NYMPH_THEFT };
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual CTCCreatureItemLevitationBase::ELevitationLeaves GetLeafType() const = 0;
    virtual void DropItems();
protected:
    virtual long GetMaxNumItems() const = 0;
    virtual void LeafUpdate();

public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_CREATURE_ITEM_LEVITATION; }
protected:
private:
    std::list<CThing*> LevitatingItems;
    long NumItems;
    long LastAddFrame;
};
#endif
