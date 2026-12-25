#ifndef FABLE_ENGINE_CTCDEADSHOTINTHINGTRACKER_H
#define FABLE_ENGINE_CTCDEADSHOTINTHINGTRACKER_H
// Layout and names: both original PDBs; donor026fd4f0 and native007c1000.
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
class CTCDeadShotInThingTracker:public CTCBase {public:
 void SetThingStuckIn(const CThing&);
private:CIntelligentPointer<const CThing> PThingStuckIn;bool HasThingStuckIn;
#ifdef FABLE_RETAIL_VT_CTCDEADSHOTINTHINGTRACKER
// Off by default. Constructor and virtual functions as in Ego_r.pdb and FableWin.pdb; class table 0x0127040C, slot beside each. Declarations only.
public:
    CTCDeadShotInThingTracker(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;                                              // slot 21
    virtual CCharString GetClassTypeName() const;                                                   // slot 22
    virtual void FrameUpdate();                                                                     // slot 9
    virtual bool HasFrameUpdate() const;                                                            // slot 8
#endif // FABLE_RETAIL_VT_CTCDEADSHOTINTHINGTRACKER
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CTCDeadShotInThingTracker)==24);
#endif
