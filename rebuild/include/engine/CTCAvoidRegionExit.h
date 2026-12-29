#ifndef FABLE_ENGINE_CTCAVOIDREGIONEXIT_H
#define FABLE_ENGINE_CTCAVOIDREGIONEXIT_H
#ifdef FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_map.h"
class CTCAvoidRegionExit : public CTCBase {
public:
    virtual void FrameUpdate();
#ifdef FABLE_RETAIL_CTCAVOIDREGIONEXIT_LIFECYCLE
    // Opt-in (rows 0x007E9360 / 0x007E93C0 / 0x007E9410): the three overrides of vtable 0x0123EFAC slots 16 / 2 / 14; Ego_r.pdb and
    // FableWin.pdb ?OnSetInLimbo@..@@UAEX_N@Z, ?OnRemove@..@@UAEXXZ, ?OnKill@..@@UAEXXZ. No layout change (the vptr is CTCBase's).
    virtual void OnRemove();                    // 0x007E93C0
    virtual void OnKill();                      // 0x007E9410
    virtual void OnSetInLimbo(bool in_limbo);   // 0x007E9360
#endif
#ifdef FABLE_RETAIL_CTCAVOIDREGIONEXIT_CLASS_TABLE
    // Opt-in (row 0x004D975C, the constructor, which writes the class table 0x0123EFAC): the constructor and the other overrides of FableWin.pdb's class record.
    // Declarations only; no layout change.
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    CTCAvoidRegionExit(CThing& thing);          // 0x004D975C
#endif
    void UpdateMarkers();
    void UpdateBestDist();
private:
    CIntelligentPointer<CThing> EntranceMarker, ExitMarker;
    unsigned long NextFrameCheck;
    static bool MarkersAcquired;
    static long FrameLastUpdated;
    static std::list<CIntelligentPointer<CThing> > EntranceMarkers, ExitMarkers;
    static std::map<CThing*,float> DistMap;
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CTCAvoidRegionExit)==32);
#endif
#endif
