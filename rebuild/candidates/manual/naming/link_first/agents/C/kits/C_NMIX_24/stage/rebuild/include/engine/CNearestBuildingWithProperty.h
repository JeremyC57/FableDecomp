#ifndef FABLE_ENGINE_CNEARESTBUILDINGWITHPROPERTY_H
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
