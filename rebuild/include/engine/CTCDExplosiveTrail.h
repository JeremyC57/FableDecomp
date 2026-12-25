#ifndef FABLE_ENGINE_CTCD_EXPLOSIVE_TRAIL_H
#define FABLE_ENGINE_CTCD_EXPLOSIVE_TRAIL_H
#ifdef FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#include "engine/CTCDriverBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
class CExplosiveTrailDef;
// Layout: Ego_r and FableWin name these members. Native AddThingToIgnore
// uses the vector at +0x20 after the four-byte STLport list at +0x1c.
class CTCDExplosiveTrail : public CTCDriverBase {
public:
#ifdef FABLE_RETAIL_VT_CTCDEXPLOSIVETRAIL
    // Opt-in of the row that stores the class table 0x01242B4C: every virtual function as FableWin.pdb lists it for the class, and the constructor.
    virtual ~CTCDExplosiveTrail();                       // 0x004E4045, a call in the deleting destructor
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    CTCDExplosiveTrail(CThing& owner);                   // 0x004E3401
#endif
    virtual void FrameUpdate();
#ifdef FABLE_RETAIL_EXPLOSIVE_TRAIL_CREATE
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_EXPLOSIVE_TRAIL; }
    static CThing* FABLE_FASTCALL Create(long def_index, const C3DVector& pos, const C3DVector& initial_direction,
                                         const CThing* ptarget);
#endif
private:
    CIntelligentPointer<const CThing> PTarget;
    long Timer;
    bool Terminated;
    std::list<std::pair<CIntelligentPointer<CThing>,long> > ComponentTraps;
    std::vector<CIntelligentPointer<CThing> > ThingsToIgnore;
    CDefPointer<const CExplosiveTrailDef> PDef;
};
#endif
#endif
