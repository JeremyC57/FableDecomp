"""hed2.py: the headers that the cure adds to C_NMIX_24, called by hed.py"""
def go(ed,new):
    ed('CAIStateGroup_LightHomeCandle.h',("""    virtual bool IsWorkCandle();                                          // slot 16 0x0090002C ?IsWorkCandle@CAIStateGroup_LightHomeCandle@@MAE_NXZ
""","""    virtual bool IsWorkCandle();                                          // slot 16 0x0090002C ?IsWorkCandle@CAIStateGroup_LightHomeCandle@@MAE_NXZ
#ifdef FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_CANDLECALLS
    // Opt-in (rows 0x00946730 0x00946850 0x00946B50 0x00946C60): public and private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
public:
    bool IsCandleInNeedOfChanging(const CThing& candle) const;            // 0x00946730
private:
    CThing* GetCandleInBuildingNeedingChanging(CThingBuilding& building) const;   // 0x00946AE0
#endif
"""))
    new('CIsCandleNeedingChanging.h',"""#ifndef FABLE_ENGINE_CISCANDLENEEDINGCHANGING_H
#define FABLE_ENGINE_CISCANDLENEEDINGCHANGING_H
// CIsCandleNeedingChanging: the predicate with which a state group looks for the next candle. Base, member and access from the class record of FableWin.pdb; size 4 in Ego_r.pdb.
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CAIStateGroup_LightHomeCandle;
class CIsCandleNeedingChanging : public std::unary_function<CIntelligentPointer<CThing>, bool> {
public:
    CIsCandleNeedingChanging(const CAIStateGroup_LightHomeCandle* home_candle) : HomeCandle(home_candle) { }
    bool operator()(const CIntelligentPointer<CThing>& thing) const;      // 0x00946C60
private:
    const CAIStateGroup_LightHomeCandle* HomeCandle;                      // +0x00
};
#endif
""")
    new('CNearestBuildingWithProperty.h',"""#ifndef FABLE_ENGINE_CNEARESTBUILDINGWITHPROPERTY_H
#define FABLE_ENGINE_CNEARESTBUILDINGWITHPROPERTY_H
// CNearestBuildingWithProperty: the functor with which CTCVillage looks for the nearest building of a kind. Base, members and access from the class record of FableWin.pdb; size 0x18 and offsets as in Ego_r.pdb.
// Its copy constructor is the compiler's own in the PDBs, so it is not declared.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ESimBuildingProperty.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
class CNearestBuildingWithProperty : public std::unary_function<CIntelligentPointer<CThingBuilding>, void> {
public:
    CNearestBuildingWithProperty(const C3DVector& pos, ESimBuildingProperty building_property);   // 0x0065846C
    void operator()(const CIntelligentPointer<CThingBuilding>& building); // 0x0065F056
    CThingBuilding* GetNearestBuilding() { return NearestBuilding; }
private:
    ESimBuildingProperty BuildingProperty;                                // +0x00
    C3DVector            Pos;                                             // +0x04
    CThingBuilding*      NearestBuilding;                                 // +0x10
    float                BestDistanceSquared;                             // +0x14
};
FABLE_STATIC_ASSERT(sizeof(CNearestBuildingWithProperty) == 0x18);
#endif
""")
    new('NAnimationEvents_CIsEventIndexEqualTo.h',"""#ifndef FABLE_ENGINE_NANIMATIONEVENTS_CISEVENTINDEXEQUALTO_H
#define FABLE_ENGINE_NANIMATIONEVENTS_CISEVENTINDEXEQUALTO_H
// NAnimationEvents::CIsEventIndexEqualTo: base, member and access from the class record of FableWin.pdb; size 4 in Ego_r.pdb.
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
namespace NAnimationEvents {
class CIsEventIndexEqualTo : public std::unary_function<CEvent, bool> {
public:
    CIsEventIndexEqualTo(unsigned long index) : Index(index) { }
    bool operator()(const CEvent& event) const { return event.Index == Index; }
private:
    unsigned long Index;                                                  // +0x00
};
}
#endif
""")
    new('CCreatureAction_DragonFlyInto.h',"""#ifndef FABLE_ENGINE_CCREATUREACTION_DRAGONFLYINTO_H
#define FABLE_ENGINE_CCREATUREACTION_DRAGONFLYINTO_H
// CCreatureAction_DragonFlyInto: functions, members and access from the class record of FableWin.pdb; its destructor and copy constructor are the compiler's own there, so none is declared.
// Offsets are those of Fable.exe (Initialise 0x008F4B00). The class stands behind a switch, as the other actions do: the including file sets it together with the
// switches of CCombatActionBase.h.
#ifdef FABLE_RETAIL_CCREATUREACTION_DRAGONFLYINTO_VIRTUAL_MODEL
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CCombatActionBase.h"
class CCreatureAction_DragonFlyInto : public CCombatActionBase {
public:
    CCreatureAction_DragonFlyInto(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points, C3DVector& previous_point, float speed, CCountedPointer<CCreatureActionBase> end_action);
    CCreatureAction_DragonFlyInto(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points, float speed, CCountedPointer<CCreatureActionBase> end_action);
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();                                            // 0x008F4B00
    virtual bool IsUsingAnimationMovement() const;
private:
    C3DVector              Dest;                                          // +0x114
    C3DVector              StartPos;                                      // +0x120
    C3DVector              PreviousPoint;                                 // +0x12C
    std::vector<C3DVector> MovementPoints;                                // +0x138
    float                  Speed;                                         // +0x144
    bool                   UsePreviousPoint;                              // +0x148
    CCountedPointer<CCreatureActionBase> PEndAction;                      // +0x14C
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_DragonFlyInto) == 0x154);
#endif
#endif
""")
