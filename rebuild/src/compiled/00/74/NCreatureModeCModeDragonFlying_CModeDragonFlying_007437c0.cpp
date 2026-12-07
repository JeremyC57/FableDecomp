// NCreatureMode::CModeDragonFlying::CModeDragonFlying(CThing*) -- CModeDragonFlyingBase(thing) (spline zeroed, tension 0.5), own vtable, the "FLYING" filter, a null end-action pointer
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the spline's CArray modelled with the STLport alloc-proxy end-of-storage member: the `push -1` of the filter name lands after the three zero stores as in retail
// Leaf: ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH58 rM4, 2026-12-07; R56-3): the constructor self respelt from the made-up `CThing*` form to the PDB ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z
//   (Ego_r + FableWin); signature only (R37-2 / R51-C), the same pointer passed on. Bytes unchanged.
//   The local CModeDragonFlyingBase stand-in keeps its inline CThing* ctor (not emitted: inlined, novtable).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007437C0 (`ret 4`). Vtable 0x0126868C = NCreatureMode::CModeDragonFlying (rtti-vtables.tsv).
// Callees: CModeBase::CModeBase(CThing*) @ 0x0073EAC0, CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0.
// Shape: the stores before the derived vtable store (+0x1c..+0x2c: the spline's CArray zeroed, Tension 0.5, the bool)
// are the inline constructor of the `__declspec(novtable)` intermediate base CModeDragonFlyingBase (its own vtable
// 0x01268658 is never stored); the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the
// literal; its CRC is one `p ? .. : ..` guard pair that VC folds into one null test.
// Layout: retail CArray is 0x0c (PDB 0x10), so every PDB offset after the spline sits 4 bytes lower.
class CThing;
class CBaseObject;

class CCharStringData { public:
    const char*   m_pData;                 // +0  (CBasicString<char>::PData)
    unsigned long m_length;                // +4  (StringLength)
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0 (default argument: the literal converts implicitly)
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};

class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long);   // 0x004014A0
};   // 0x004014A0: CRC

class CAnimFilterOfGroup { public:                // vtable 0x01267568
    virtual void v00();
    CCharString   Group;                   // +4
    unsigned long GroupCRC;                // +8
    CAnimFilterOfGroup(const CCharString& group)
        : Group()
    {
        Group = group;
        GroupCRC = CCRC::Calc(0, group.m_pData == 0 ? "" : group.m_pData->m_pData, group.m_pData == 0 ? 0 : group.m_pData->m_length);   // one shared null test (CSE of the two guards)
    }
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


struct CModeBase {                         // CTCCreatureModeManager::CModeBase, sizeof 0x1c (vtable 0x012673CC)
    virtual void v00();
    unsigned char _body[0x18];             // ParentThing, WeaponBasedFilter, FramesBeforeRemovingSelf, Active
    CModeBase(CThing* thing);              // 0x0073EAC0
};

#include "engine/C3DVector.h"

template <class T> struct CArrayAllocProxy {   // STLport _STLP_alloc_proxy: the end-of-storage pointer with its own constructor
    T* p;
    CArrayAllocProxy(T* v) : p(v) { }
};
#include "engine/CArray.h"

class CCardinalSpline { public:                   // retail 0x14 (PDB 0x18 with the 16-byte CArray)
    CArray<C3DVector> ControlPoints;       // +0
    float             Tension;             // +0xc
    bool              EndPointsConnected;  // +0x10
    CCardinalSpline() : Tension(0.5f), EndPointsConnected(false) { }
};

class CCreatureActionBase;
struct SCountBlock;
#include "engine/CCountedPointer.h"

namespace NCreatureMode {

struct __declspec(novtable) CModeDragonFlyingBase : CModeBase {   // vtable 0x01268658 (never stored here: novtable)
    CCardinalSpline FlightSpline;          // +0x1c
    float           SplinePercentageComplete;   // +0x30
    float           LegAnimAlpha;          // +0x34
    CModeDragonFlyingBase(CThing* thing) : CModeBase(thing) { }
};

struct CModeDragonFlying : CModeDragonFlyingBase {   // vtable 0x0126868C
    CAnimFilterOfGroup Filter;                       // +0x38
    C3DVector          Destination;                  // +0x44
    C3DVector          StartPos;                     // +0x50
    C3DVector          PreviousPos;                  // +0x5c
    float              DistanceToTravel;             // +0x68
    float              Speed;                        // +0x6c
    float              StartSpeed;                   // +0x70
    float              MovementDuringAnimationLoop;  // +0x74
    float              Acceleration;                 // +0x78
    float              AnimLength;                   // +0x7c
    CCountedPointer<CCreatureActionBase> PEndAction; // +0x80
    long               NumAnimLoops;                 // +0x88
    long               NumAnimLoopsToDo;             // +0x8c
    bool               FirstFrame;                   // +0x90
    bool               UsePreviousPos;               // +0x91
    virtual void v00();
    CModeDragonFlying(CThing& thing);
};

CModeDragonFlying::CModeDragonFlying(CThing& thing)
    : CModeDragonFlyingBase(&thing)
    , Filter("FLYING")
{
}

}