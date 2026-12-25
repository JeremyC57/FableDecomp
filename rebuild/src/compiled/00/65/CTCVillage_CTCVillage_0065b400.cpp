// CTCVillage::CTCVillage(CThing* parent) -- village component ctor: CTCBase(parent), cleared frame counters, seventeen empty retail 4-byte lists and the crime set, cleared state flags/frames, the two guard intelligent pointers, then InitialiseSecuritySweeps()
// Leaf: ??0CTCVillage@@QAE@AAVCThing@@@Z
// Pick-any: ??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ (home 0x004AC8A0) is emitted here but not referenced; the copy is the one the landed 0x0065B598 emits (PK_DEBT).
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCVillage@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065B400, length 408 bytes (frame-pointer, size-optimised module: the
// neighbouring InitialiseSecuritySweeps 0x00659085 sits at an odd address).
// Vtables: CTCVillage 0x0125A9AC (rtti-vtables.tsv), CIntelligentPointer<CThingAICreature> 0x0123E7E0.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800; per-element-type list<...>::list(const allocator&) 0x0065F1AD,
// 0x00512870, 0x004B8920 (list<CIntelligentPointer<CThing> >, x6), 0x0065F1DF, 0x0065F211, 0x0065F243, 0x0065F25E,
// 0x0065F279, 0x0065F294, 0x0065F2AF, 0x0065F2CA, 0x0065F2E5; set<long>::set() 0x005157F0;
// CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (x2); CTCVillage::InitialiseSecuritySweeps() 0x00659085.
// Layout: engine/CTCVillage.h carries Ego_r.pdb offsets with 12-byte lists and a 16-byte set; retail STLport lists are
// one sentinel pointer (4 bytes) and the set 12 bytes, so every member after VillageBuildings sits lower in retail:
// lists +0x28..+0x60, PlayersCrimes +0x64, VillageMarkers +0x70, VillageDummies +0x74, Initialised +0x78 (PDB +0x104,
// delta 0x8C from here on), GuardFollowingPlayer +0xBD (odd: pack(1) on the pointer classes, as in the PDB),
// GuardWarningHero +0xDC, CurrentIsHeroCriminal +0xE4 (retail sizeof 0xE8). Local model.
// Shape: `optimize("s")` with frame pointers (the CTCKraken ctor 0x004DEFA7 model): each list's default `allocator()`
// argument is an empty temporary homed in the top byte of the dead parent slot (`lea eax,[ebp+0Bh]`); init-list
// members in declaration order, ebx zero register; the intelligent pointer's inline derived ctor stores its vtable
// after the out-of-line base ctor.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
#pragma pack(pop)
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE   // the _List_base constructors are called out of line
#include "stlport/fable_containers.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CThingBuilding;
class CThingObject;
class CThingTrackNode;
class CVillageTaskTorch;
class CVillageTaskHorn;
class CVillageTaskPatrol;
class CVillageTaskPickCrops;
class CVillageTaskSecuritySweep;
class CVillageTaskCarryCrate;
class CThingMarker;
struct CEmptyAllocator {                        // std::allocator<T> (empty)
    CEmptyAllocator() {}
};
typedef std::list<CIntelligentPointer<CThingBuilding> > CBuildingList; // _List_base ctor 0x0065F1AD
struct CCreatureList {      void* _M_node; CCreatureList(const CEmptyAllocator& a = CEmptyAllocator());      };  // 0x00512870
struct CThingList {         void* _M_node; CThingList(const CEmptyAllocator& a = CEmptyAllocator());         };  // 0x004B8920
typedef std::list<CIntelligentPointer<CThingObject> > CObjectList; // _List_base ctor 0x0065F1DF
typedef std::list<CIntelligentPointer<CThingTrackNode> > CTrackNodeList; // _List_base ctor 0x0065F211
typedef std::list<CCountedPointer<CVillageTaskTorch> > CTorchTaskList; // _List_base ctor 0x0065F243
typedef std::list<CCountedPointer<CVillageTaskHorn> > CHornTaskList; // _List_base ctor 0x0065F25E
typedef std::list<CCountedPointer<CVillageTaskPatrol> > CPatrolTaskList; // _List_base ctor 0x0065F279
typedef std::list<CCountedPointer<CVillageTaskPickCrops> > CCropTaskList; // _List_base ctor 0x0065F294
typedef std::list<CCountedPointer<CVillageTaskSecuritySweep> > CSweepTaskList; // _List_base ctor 0x0065F2AF
typedef std::list<CCountedPointer<CVillageTaskCarryCrate> > CCrateTaskList; // _List_base ctor 0x0065F2CA
typedef std::list<CIntelligentPointer<CThingMarker> > CMarkerList; // _List_base ctor 0x0065F2E5
#define FABLE_RETAIL_STLP_SET
#include "stlport/fable_map.h"
extern template std::set<long>::set();   // 0x005157F0
typedef std::set<long> CLongSet;
class CVillageDef;
struct CVillageDefPointer {
    const CVillageDef* Object;
    CVillageDefPointer() : Object(0) {}
};
#include "engine/C3DVector.h"

class CTCVillage : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCVillage();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnCreate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void OnKill();
    virtual void OnInitialActivate();
 public:
    long             TorchTasksUpdateFrame;                  // +0x0c
    long             FrameStartedSecuritySweep;              // +0x10
    C3DVector        PositionPlayerWasInWhenSecuritySweepCalculated; // +0x14
    long             LastAweCrowdEventFrame;                 // +0x20
    long             LastLynchCrowdEventFrame;               // +0x24
    CBuildingList    VillageBuildings;                       // +0x28
    CCreatureList    VillagePeople;                          // +0x2c
    CThingList       VillageTorches;                         // +0x30
    CThingList       VillageHorns;                           // +0x34
    CThingList       VillageGates;                           // +0x38
    CObjectList      VillageCrops;                           // +0x3c
    CThingList       VillageCages;                           // +0x40
    CThingList       VillageCampfires;                       // +0x44
    CTrackNodeList   VillagePatrols;                         // +0x48
    CTorchTaskList   TorchTasks;                             // +0x4c
    CHornTaskList    HornTasks;                              // +0x50
    CPatrolTaskList  PatrolTasks;                            // +0x54
    CCropTaskList    CropTasks;                              // +0x58
    CSweepTaskList   SecuritySweepTasks;                     // +0x5c
    CCrateTaskList   CrateTasks;                             // +0x60
    CLongSet         PlayersCrimes;                          // +0x64
    CMarkerList      VillageMarkers;                         // +0x70
    CThingList       VillageDummies;                         // +0x74
    bool             Initialised;                            // +0x78
    bool             InitiallyPopulated;                     // +0x79
    bool             HasBeenInitiallyPopulated;              // +0x7a
    bool             HornTasksAdded;                         // +0x7b
    bool             IsEnemyBecauseOfCrime;                  // +0x7c
    long             FramePlayerLastSeenByGuard;             // +0x80
    bool             InCurfew;                               // +0x84
    long             NumGuards;                              // +0x88
    long             HouseCurrentlyChecking;                 // +0x8c
    bool             TimeIsPaused;                           // +0x90
    CVillageDefPointer PDef;                                 // +0x94
    long             StanceToHero;                           // +0x98 EVillageStanceToHero
    long             TimeStopIndex;                          // +0x9c
    long             AmountOfFineAlreadyPaid;                // +0xa0
    long             NextGuardRespawn;                       // +0xa4
    long             FrameBribeEnds;                         // +0xa8
    long             FrameForNextGuardGreeting;              // +0xac
    bool             WorkTimeAccordingToCrier;               // +0xb0
    bool             CurfewTimeAccordingToCrier;             // +0xb1
    bool             Limbo;                                  // +0xb2
    bool             LaggyLimbo;                             // +0xb3
    bool             SecuritySweepUrgent;                    // +0xb4
    float            InitialSecuritySweepRadius;             // +0xb8
    bool             TeacherTeaching;                        // +0xbc
    CIntelligentPointer<CThingAICreature> GuardFollowingPlayer;        // +0xbd
    long             NextFrameToFollowPlayer;                // +0xc8
    bool             LightActiveStateToChange;               // +0xcc
    long             MaxFrameToAssignTask;                   // +0xd0
    long             HeroEnemyOfGuardsUntil;                 // +0xd4
    long             LastFrameApologised;                    // +0xd8
    CIntelligentPointer<CThingAICreature> GuardWarningHero;            // +0xdc
    bool             CurrentIsHeroCriminal;                  // +0xe4

    CTCVillage(CThing& parent);
    private:
    void InitialiseSecuritySweeps();
    public:
                         // 0x00659085
};

#pragma optimize("s", on)    // the constructor and ??_GCTCVillage 0x0066126B are compiled for size
CTCVillage::CTCVillage(CThing& parent)
    : CTCBase(parent)
    , TorchTasksUpdateFrame(0)
    , LastAweCrowdEventFrame(0)
    , LastLynchCrowdEventFrame(0)
    , Initialised(false)
    , InitiallyPopulated(false)
    , HasBeenInitiallyPopulated(false)
    , IsEnemyBecauseOfCrime(false)
    , FramePlayerLastSeenByGuard(0)
    , NumGuards(0)
    , HouseCurrentlyChecking(0)
    , TimeIsPaused(false)
    , TimeStopIndex(0)
    , AmountOfFineAlreadyPaid(0)
    , FrameBribeEnds(0)
    , FrameForNextGuardGreeting(0)
    , Limbo(false)
    , LaggyLimbo(false)
    , TeacherTeaching(false)
    , NextFrameToFollowPlayer(0)
    , HeroEnemyOfGuardsUntil(0)
    , LastFrameApologised(0)
    , CurrentIsHeroCriminal(false)
{
    InitialiseSecuritySweeps();
}

#pragma optimize("", on)     // the copies of the set functions get the setting that Fable.exe has for them; the function above is not affected
