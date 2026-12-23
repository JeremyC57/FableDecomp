// CTCVillage::~CTCVillage() -- detach every live villager from this village (village-member interface 35, SetPVillage(0)), then destroy the members in reverse order and chain to the CTCBase destructor
// Leaf: ??1CTCVillage@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed.
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065B598, length 325 bytes; size TU (unaligned entry): `optimize("s",on)`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50; IS_THING_ALIVE (__fastcall, `T* const&`) 0x0040DCE0;
//   std::bitset<>::test(size_t) const 0x00410DE0 (the thing's interface bitset at +0x20); CVectorMap<ETCInterfaceType,
//   CTCBase*>::LowerBound 0x0040F020 (inlined GetTC, key homed in the IS_THING_ALIVE temporary's slot);
//   CTCVillageMember::SetPVillage(CTCVillage*) 0x007EE270; ~CBaseIntelligentPointer 0x00A01C10; the member containers'
//   destructors (catalog labels "CActiveFile::OnReadFinished" are propagated): list<CIntelligentPointer<CThing>> 0x004B8940,
//   list<CIntelligentPointer<CThingMarker>> 0x0065F300, the set<long> tree destructor 0x004AC140, the six task lists 0x006605FA .. 0x0066066D,
//   list<CIntelligentPointer<CThingTrackNode>> 0x0065F22C, list<CIntelligentPointer<CThingObject>> 0x0065F1FA,
//   list<CIntelligentPointer<CThingAICreature>> 0x00512890, list<CIntelligentPointer<CThingBuilding>> 0x0065F1C8;
//   CTCBase::~CTCBase 0x00686830 (manifest "~CChunkedFileChunk" is propagated).
// Layout: engine/CTCVillage.h carries the PDB offsets with 12-byte lists; retail STLport lists are the bare 4-byte head
//   pointer (as in the landed AddTorchToVillage 0x006592E2: VillageTorches +0x30) and the set is 12 bytes, so retail is
//   VillageBuildings +0x28 .. VillageDummies +0x74 and PDB-0x8c from Initialised (PDef +0x94, GuardFollowingPlayer +0xBD,
//   GuardWarningHero +0xDC; the landed OnKill 0x0065B0B4 uses the same -0x8c shift). Local model for that reason.
// Shape: the villager walk re-reads the list head for the end test; the member pointer is uninitialised when the
//   interface is absent (retail calls SetPVillage on the stale [ebp-8]); the CDefPointer release is inline
//   (`dec [ecx+4] ; jne ; call [eax+4]` then `and [edi],0`).
// Run erase (2026-12-08): PlayersCrimes (Ego_r set<long,std::less<long>,std::allocator<long> >, retail +0x64) is the shared STLport
//   std::set<long> of stlport/fable_map.h (was the row-local CCrimeSet stand-in): the implicit ~set calls the tree destructor, so the
//   call at 0x0065B654 binds ??1?$_Rb_tree<long,...> 0x004AC140 by its STLport spelling (was the made-up ??1CCrimeSet@@QAE@XZ).
//   FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY keeps the tree destructor declared only, so this /Os TU references the /O2 COMDAT 0x004AC140
//   instead of emitting its own /Os copies of ~_Rb_tree / _M_erase (pick-any NEQ at 0x004AC140 / 0x004A9CB0 otherwise).
// B_LISTSWAP_1 (2026-12-22): CThingPointerList (VillageTorches, VillageHorns, VillageGates, VillageCages, VillageCampfires, VillageDummies) is the shared STLport
//   list; its six destructor calls bind ~_List_base 0x004B8940 (was the stand-in ??1CThingPointerList@@QAE@XZ).
// The other list members are the shared STLport list too: each destructor call binds ~_List_base of its element type (were the stand-ins ??1CMarkerPointerList and
//   eight like it). VillagePeople keeps its own model.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#pragma optimize("s", on)
class CTCBase;
class CBaseObject;
class CTCVillage;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274>       m_present;                    // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    bool HasTC(long type) const { return m_present.test(type); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return it->second;
    }
};
class CThingAICreature : public CThing {};
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 = IS_THING_ALIVE<CThing*> (FableWin ??$IS_THING_ALIVE@PAVCThing@@@@YI_NABQAVCThing@@@Z; agentNF16)

class CTCVillageMember { public:
    void SetPVillage(CTCVillage* village);      // 0x007EE270
};

class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"

struct SPersonNode {                            // STLport list node: next, prev, value
    SPersonNode* _M_next;
    SPersonNode* _M_prev;
    CBaseIntelligentPointer _M_data;            // CIntelligentPointer<CThingAICreature>
};

typedef std::list<CIntelligentPointer<CThing> > CThingPointerList;                  // ~_List_base 0x004B8940
class CThingMarker; class CThingTrackNode; class CThingObject; class CThingBuilding;
class CVillageTaskCarryCrate; class CVillageTaskSecuritySweep; class CVillageTaskPickCrops; class CVillageTaskPatrol; class CVillageTaskHorn; class CVillageTaskTorch;
typedef std::list<CIntelligentPointer<CThingMarker> > CMarkerPointerList;                     // ~_List_base 0x0065F300
typedef std::list<CCountedPointer<CVillageTaskCarryCrate> > CCrateTaskList;                   // ~_List_base 0x0066066D
typedef std::list<CCountedPointer<CVillageTaskSecuritySweep> > CSecuritySweepTaskList;        // ~_List_base 0x00660656
typedef std::list<CCountedPointer<CVillageTaskPickCrops> > CCropTaskList;                     // ~_List_base 0x0066063F
typedef std::list<CCountedPointer<CVillageTaskPatrol> > CPatrolTaskList;                      // ~_List_base 0x00660628
typedef std::list<CCountedPointer<CVillageTaskHorn> > CHornTaskList;                          // ~_List_base 0x00660611
typedef std::list<CCountedPointer<CVillageTaskTorch> > CTorchTaskList;                        // ~_List_base 0x006605FA
typedef std::list<CIntelligentPointer<CThingTrackNode> > CTrackNodePointerList;               // ~_List_base 0x0065F22C
typedef std::list<CIntelligentPointer<CThingObject> > CObjectPointerList;                     // ~_List_base 0x0065F1FA
typedef std::list<CIntelligentPointer<CThingBuilding> > CBuildingPointerList;                 // ~_List_base 0x0065F1C8
struct CCreaturePointerList {                   // list<CIntelligentPointer<CThingAICreature>>
    SPersonNode* _M_node;
    ~CCreaturePointerList();                    // 0x00512890
};

struct CDefPointee {
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long RefCount;                              // +0x04
    void Release()
    {
        if (--RefCount == 0)
            Destroy();
    }
};
struct CVillageDefPointer {                     // CDefPointer<const CVillageDef>
    CDefPointee* Object;
    FABLE_FORCEINLINE ~CVillageDefPointer()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
};


#pragma pack(push, 1)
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
 public:                   // vtable 0x0125A9AC
    long  TorchTasksUpdateFrame;                // +0x0c
    long  FrameStartedSecuritySweep;            // +0x10
    float PositionPlayerWasInWhenSecuritySweepCalculated[3];   // +0x14
    long  LastAweCrowdEventFrame;               // +0x20
    long  LastLynchCrowdEventFrame;             // +0x24
    CBuildingPointerList   VillageBuildings;    // +0x28
    CCreaturePointerList   VillagePeople;       // +0x2c
    CThingPointerList      VillageTorches;      // +0x30
    CThingPointerList      VillageHorns;        // +0x34
    CThingPointerList      VillageGates;        // +0x38
    CObjectPointerList     VillageCrops;        // +0x3c
    CThingPointerList      VillageCages;        // +0x40
    CThingPointerList      VillageCampfires;    // +0x44
    CTrackNodePointerList  VillagePatrols;      // +0x48
    CTorchTaskList         TorchTasks;          // +0x4c
    CHornTaskList          HornTasks;           // +0x50
    CPatrolTaskList        PatrolTasks;         // +0x54
    CCropTaskList          CropTasks;           // +0x58
    CSecuritySweepTaskList SecuritySweepTasks;  // +0x5c
    CCrateTaskList         CrateTasks;          // +0x60
    std::set<long>         PlayersCrimes;       // +0x64
    CMarkerPointerList     VillageMarkers;      // +0x70
    CThingPointerList      VillageDummies;      // +0x74
    unsigned char          _pad_0x78[0x1c];     // Initialised .. TimeIsPaused
    CVillageDefPointer     PDef;                // +0x94
    unsigned char          _pad_0x98[0x25];     // StanceToHero .. TeacherTeaching
    CBaseIntelligentPointer GuardFollowingPlayer;   // +0xbd
    unsigned char          _pad_0xc5[0x17];
    CBaseIntelligentPointer GuardWarningHero;   // +0xdc
    bool                   CurrentIsHeroCriminal;   // +0xe4
    unsigned char          _pad_0xe5[3];
};
#pragma pack(pop)

CTCVillage::~CTCVillage()
{
    for (SPersonNode* node = VillagePeople._M_node->_M_next; node != VillagePeople._M_node; node = node->_M_next) {
        CThingAICreature* person = (CThingAICreature*)node->_M_data.GetPItem();
        if (IS_THING_ALIVE<CThing*>(person)) {
            CTCVillageMember* member;
            if (person->HasTC(35))
                member = (CTCVillageMember*)person->GetTC(35);
            member->SetPVillage(0);
        }
    }
}
