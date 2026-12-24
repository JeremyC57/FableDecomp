// CTCCreatureNavigation::CTCCreatureNavigation(CThing* parent) -- creature navigation component: no navigator, empty navigator and steering-agent vectors, a zeroed navigation target, no thing to avoid; FrameLastNavigated -1 and CalculatingNewRoute set
// Leaf: ??0CTCCreatureNavigation@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureNavigation@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CC170, length 106 bytes (+ int3 padding). Vtable 0x0125EC24 (CTCCreatureNavigation).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 (then the
// CIntelligentPointer<const CThing> vtable 0x01237F1C).
// Layout: Ego_r.pdb CTCCreatureNavigation with retail 12-byte vectors (everything after PossibleNavigators sits 4 bytes lower, after
// Agents 8): PNavigator +0xC, PossibleNavigators +0x10, NavigationTarget +0x1C (CNavigationInput: Destination +0, Proximity +0xC,
// MovementType +0x10, Speed +0x14), Speed +0x34, PThingToNotAvoid +0x38, Agents +0x40, NextUpdate +0x4C, FrameLastNavigated +0x50,
// CalculatingNewRoute +0x54, CanMoveThroughSolidObjects +0x55, GotNavigationTarget +0x56, ProximityForDirectApproach +0x58,
// CurrentSpeed +0x5C. The destination vector has a trivial ctor (not stored).
// Shape: the zero members are initialisers (one ebx zero register, vectors as STLport _Vector_base + alloc proxy); the -1 and
// the `true` store come last: they are body assignments.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CThing;
template <class T> struct SRetailAllocProxy {   // STLport _STLP_alloc_proxy: the end-of-storage pointer
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {       // STLport vector (12 bytes): _Vector_base start / finish + the alloc proxy
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};
#include "engine/C3DVector.h"
class CNavigationInput { public:                       // 24 bytes
    C3DVector Destination;                      // +0x00
    float     Proximity;                        // +0x0c
    long      MovementType;                     // +0x10 EMovementType
    float     Speed;                            // +0x14
    CNavigationInput() : Proximity(0), MovementType(0), Speed(0) {}
};
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CNavigatorBase;
class CSteeringAgent;
class CTCCreatureNavigation : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCCreatureNavigation();   // 0x006CC1E0, called by the deleting destructor 0x006CD7F0
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnSetInLimbo(bool);
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
public:
    CNavigatorBase* PNavigator;                 // +0x0c
    CRetailVector<CNavigatorBase*> PossibleNavigators;      // +0x10
    CNavigationInput NavigationTarget;          // +0x1c
    float Speed;                                // +0x34
    CIntelligentPointer<const CThing> PThingToNotAvoid;         // +0x38
    CRetailVector<const CSteeringAgent*> Agents;            // +0x40
    long NextUpdate;                            // +0x4c
    long FrameLastNavigated;                    // +0x50
    bool CalculatingNewRoute;                   // +0x54
    bool CanMoveThroughSolidObjects;            // +0x55
    bool GotNavigationTarget;                   // +0x56
    float ProximityForDirectApproach;           // +0x58
    float CurrentSpeed;                         // +0x5c
    CTCCreatureNavigation(CThing& parent);
};

CTCCreatureNavigation::CTCCreatureNavigation(CThing& parent)
    : CTCBase(parent)
    , PNavigator(0)
    , Speed(0)
    , NextUpdate(0)
    , CanMoveThroughSolidObjects(false)
    , GotNavigationTarget(false)
    , ProximityForDirectApproach(0)
    , CurrentSpeed(0)
{
    FrameLastNavigated = -1;
    CalculatingNewRoute = true;
}