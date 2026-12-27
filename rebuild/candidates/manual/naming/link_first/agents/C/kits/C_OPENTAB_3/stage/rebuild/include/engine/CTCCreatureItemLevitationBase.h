#ifndef FABLE_ENGINE_CTCCREATUREITEMLEVITATIONBASE_H
#define FABLE_ENGINE_CTCCREATUREITEMLEVITATIONBASE_H
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CTCCreatureItemLevitationBase : public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
    // Opt-in (rows 0x004DE6B6 0x004DE6E5 0x004DE6E9 0x004DE6EC 0x004DE742): the rest of the class by Ego_r.pdb and FableWin.pdb. Class table 0x0124156C. The destructor
    // 0x004DE6ED is the compiler's own (both PDBs), so it is not declared. No layout change.
    CTCCreatureItemLevitationBase(CThing& thing);                        // 0x004DE6B6
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21 0x004DE6E5
    virtual void FrameUpdate();                                          // slot 9 0x007F8300
    virtual bool HasFrameUpdate() const;                                 // slot 8 0x004DE6E9
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_CREATURE_ITEM_LEVITATION; }
    enum ELevitationLeaves { LEVITATION_HERO_PICK_UP_FEED_BACK, LEVITATION_NYMPH_THEFT };
    virtual ELevitationLeaves GetLeafType() const=0;
    virtual void DropItems();
protected:
    virtual long GetMaxNumItems() const=0;
    virtual void LeafUpdate();
private:
    std::list<CThing*> LevitatingItems;
    long NumItems;
    long LastAddFrame;
};
#endif
