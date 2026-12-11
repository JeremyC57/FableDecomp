#ifndef FABLE_ENGINE_CNAVREGIONCONNECTION_H
#define FABLE_ENGINE_CNAVREGIONCONNECTION_H
#include "engine/CNavRegion.h"
class CNavRegionConnection {
public:
    CNavRegion* FirstRegion;                                             // +0x0
    CNavRegion* SecondRegion;                                            // +0x4
    long        NumberOfConnections;                                     // +0x8
    CNavRegionConnection(CNavRegion& first_region, CNavRegion& second_region) : FirstRegion(&first_region), SecondRegion(&second_region), NumberOfConnections(1) { }
    CNavRegion& GetRegionConnectedTo(const CNavRegion& region) const { return &region == FirstRegion ? *SecondRegion : *FirstRegion; }
};
FABLE_STATIC_ASSERT_AT(42, sizeof(CNavRegionConnection) == 12);
#endif
