// CAIStateGroup_WorkAtSchool::GetRandomOccupiedSeatInBuilding(CThingBuilding& building) const -- one of the building's occupied seats, picked with the world's random seed, or null
// Leaf: ?GetRandomOccupiedSeatInBuilding@CAIStateGroup_WorkAtSchool@@IBEPAVCThingObject@@AAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009431E0, length 220 bytes (+ int3 padding), `ret 4`.
// Name: Ego_r.pdb 0x00967130 and FableWin.pdb 0x02BA1220, protected const. The row had the name of its byte twin 0x00938BF0,
//   CAIStateGroup_UsesSeat::GetRandomFreeSeatInBuilding, which collects with CAddFreeSeatToList. This one calls the for_each of
//   CAddOccupiedSeatToList 0x00943990, whose operator() 0x009438F0 takes the seats that are in use.
// Caller: CAIStateGroup_WorkAtSchool::Update 0x009432C0 (three calls).
// Callees: CVectorMap::LowerBound 0x0040F020, std::for_each 0x00943990 (__fastcall, the functor returned by hidden pointer),
//   CAIStateGroupBase::GetPWorldSeed 0x008FCFD0, GFROR13 0x00497890 (__fastcall), free 0x00BFEA14 (the vector's storage, two paths).
// Shape: as in 0x00938BF0. The lookup key and the returned functor both live in the dead `building` argument slot; the inline random step
//   is `seed = ROR13(seed * 0x24a1 + 0x24df)` and `range ? seed % range : 0`.
#include "fable_compiler.h"
class CTCBase;
class CThing;
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x004365B0.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CThingBuilding.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CThingObject;
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "engine/CAIBrain.h"

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_GETRANDOMOCCUPIEDSEAT_DECL
#include "engine/CAIStateGroup_WorkAtSchool.h"

extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
long __fastcall GFROR13(unsigned long);   // 0x00497890

// The seat list is a std::list at +0x0C of the component of interface 0x21; the collector is FableWin.pdb's CAddOccupiedSeatToList
//   (??0CAddOccupiedSeatToList@@QAE@AAV?$vector@PAVCThingObject@@..@Z; no engine header), applied over the list's const iterators.
class CAddOccupiedSeatToList {
public:
    CAddOccupiedSeatToList(std::vector<CThingObject*>& seats) : SeatList(&seats) { }
    void operator()(const CIntelligentPointer<CThing>& thing) const;   // 0x009438F0
private:
    std::vector<CThingObject*>* SeatList;
};

struct CTCBuildingSeats {                       // interface 0x21
    unsigned char _pad[0xC];
    std::list<CIntelligentPointer<CThing> > m_seats;   // +0x0C (STLport: the node pointer)
};

// CAIStateGroupBase::GetRandom's text on the shared seed, for the class of the shared header
static inline unsigned long GetRandomBelow(unsigned long* seed, unsigned long range)
{
    *seed = *seed * 0x24a1 + 0x24df;
    *seed = GFROR13(*seed);
    return range ? *seed % range : 0;
}

CThingObject* CAIStateGroup_WorkAtSchool::GetRandomOccupiedSeatInBuilding(CThingBuilding& building) const
{
    CTCBuildingSeats* comp;
    if (building.GetTC(TCI_THING_OWNER, &comp)) {
        const std::list<CIntelligentPointer<CThing> >& seatList = comp->m_seats;
        std::vector<CThingObject*> seats;
        std::for_each(seatList.begin(), seatList.end(), CAddOccupiedSeatToList(seats));
        if (!seats.empty()) {
            long count = seats.size();
            CThingObject* seat = seats[GetRandomBelow(GetPWorldSeed(), count)];
            return seat;
        }
    }
    return 0;
}
