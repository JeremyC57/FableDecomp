#ifndef FABLE_ENGINE_CTCHEROPODIUM_H
#define FABLE_ENGINE_CTCHEROPODIUM_H
#ifdef FABLE_RETAIL_HERO_PODIUM_PASS32
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

// The 00771DB0 constructor and both PDBs identify the four data members.
class CTCHeroPodium : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_HERO_PODIUM; }
    bool GetCrowdPos(const C3DVector& from, C3DVector& result);
private:
    long NumberOfCrowdOccupants;
    std::vector<long> CrowdOccupation;
    C3DVector E_X;
    C3DVector E_Y;
};
FABLE_STATIC_ASSERT(sizeof(CTCHeroPodium) == 0x34);
#endif
#endif
