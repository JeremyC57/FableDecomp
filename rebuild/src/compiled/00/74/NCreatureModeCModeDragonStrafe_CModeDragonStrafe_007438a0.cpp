// NCreatureMode::CModeDragonStrafe::CModeDragonStrafe(CThing*) -- CModeDragonFlyingBase(thing), own vtable, the "STRAFE" filter, Timer = 0, Speed = 0
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the spline's CArray modelled with the STLport alloc-proxy end-of-storage member: the `push -1` of the filter name lands after the three zero stores as in retail
// Leaf: ??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeDragonStrafe@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007438A0 (`ret 4`). Vtable 0x012686C8 = NCreatureMode::CModeDragonStrafe (rtti-vtables.tsv); the manifest label CModeDragonFlying is propagated.
// Callees: CModeBase::CModeBase(CThing&) @ 0x0073EAC0, CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0.
// Shape: the stores before the derived vtable store (+0x1c..+0x2c: the spline's CArray zeroed, Tension 0.5, the bool)
// are the inline constructor of the intermediate base CModeDragonFlyingBase (the compiler drops the store of its own vtable
// 0x01268658); the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the
// literal; its CRC is one `p ? .. : ..` guard pair that VC folds into one null test.
// Layout: retail CArray is 0x0c (PDB 0x10), so every PDB offset after the spline sits 4 bytes lower.
// Shared headers (editor ED2, 2026-12-23): CModeDragonFlyingBase, CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_INLINE_CTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeDragonFlyingBase.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

class CCreatureActionBase;
struct SCountBlock;
#include "engine/CCountedPointer.h"

namespace NCreatureMode {

struct CModeDragonStrafe : CModeDragonFlyingBase {   // vtable 0x012686C8
    CAnimFilterOfGroup Filter;                       // +0x38
    long               Timer;                        // +0x44
    long               BurninateStartTime;           // +0x48
    long               BurninateDuration;            // +0x4c
    bool               Burninated;                   // +0x50
    float              Speed;                        // +0x54
public:
    // slot 0: the implicit destructor, 0x00743960
    virtual unsigned long GetType() const;                                                     // slot 1  0x00743940
    virtual void FrameUpdate();                                                                // slot 3  0x008E07F0
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00743950
    virtual void OnActivate();                                                                 // slot 5  0x008DC600
    virtual void OnDeactivate();                                                               // slot 6  0x008DC660
public:

    CModeDragonStrafe(CThing& thing);
};

CModeDragonStrafe::CModeDragonStrafe(CThing& thing)
    : CModeDragonFlyingBase(thing)
    , Filter("STRAFE")
    , Timer(0)
    , Speed(0)
{
}

}
