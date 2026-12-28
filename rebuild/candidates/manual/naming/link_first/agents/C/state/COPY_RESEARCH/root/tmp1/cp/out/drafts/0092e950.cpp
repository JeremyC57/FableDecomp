// CAIStateGroup_MinionFindPersonalSpace::IsRunnable() -- when the creature's personal space is being invaded, search the rough box of the personal-space radius around it for the invader and latch the first one found
// Leaf: ?IsRunnable@CAIStateGroup_MinionFindPersonalSpace@@UAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z. Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092E950, length 308 bytes (+ int3 padding).
// Callees: IsSpaceInvader(const CThingCreatureBase&) const @ 0x0092E890, CThingPhysical::PeekPos @ 0x006A4D00
// (+0x60 sub-object + 0xc; manifest "DoSizeof" is propagated), CThingCreatureBase::GetPersonalSpaceRadius @ 0x00661CC0 (`fld [g] ; ret`,
// so the object expression is evaluated and ignored), CThing::GetPosition @ 0x004C73D0, __ftol2 @ 0x00BFEA70 (x3),
// CAIStateGroupBase::GetWorld @ 0x008FCFC0, the world's thing-search tools (+0x20) GetAllThingsInRoughArea<CThingCreatureBase> @ 0x00725F10,
// free @ 0x00BFEA14 (the vector block), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (vtable 0x0123E7D8).
// Shape: the box is built by a centre/radius C2DBoxI constructor from the truncated position and the truncated radius
// (x and y then become the far corner in place); the result is a std::vector<CThingCreatureBase*>; the loop re-reads `last` each pass and returns from inside. The PCreature reads go through an inline
// GetCreature() accessor and the world pointer is a named local (GetPWorld runs before the argument pushes).
// The search is the shared CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase> 0x00725F10, whose body is visible as in retail: `found` does not escape (its
// start stays in ebx across the loop, the zero stays in ebp). The box centre is C3DVector::ToC2DCoordI (FableWin.pdb); with the two conversions written in place the
// register of the far corner differs (309 v 308 bytes). The filter, box and search sit in a nested block: VC7.1 packs escaped locals by lexical scope, so
// the latch temporary in the loop then shares the filter's frame slot as in retail.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
class CTCBase;
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound (this TU's copy) -- the inlined
// GetInterface<T>() shape of the landed AI bodies (hit path: lookup result; miss path: the never-written slot).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERSONALSPACE_PASS24
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
// Inline-budget: noinline (shared-header switch _STLP_VECTOR_OVERFLOW_OUTOFLINE) -- _M_insert_overflow in the copy of 0x00725F10, which calls it in Fable.exe.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

struct CIntelligentPointerThing : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>
    virtual void v00();
    CIntelligentPointerThing(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); return *this; }
};

// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

long __fastcall GFGetCurrentFrame();            // 0x0049D870
unsigned long __fastcall GFROR13(unsigned long value);   // 0x00497890

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void v13();
    virtual long GetTimeToInitiate();           // slot 14 (+0x38)
    virtual void v15(); virtual void v16(); virtual void v17();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    unsigned long* GetPWorldSeed();             // 0x008FCFD0
    // the landed GetRandomObject random step: seed = ror13(seed*0x24A1 + 0x24DF), r = seed % range
    unsigned long Random(unsigned long range)
    {
        unsigned long* seed = GetPWorldSeed();
        unsigned long next = *seed * 0x24A1U + 0x24DFU;
        *seed = next;
        unsigned long rotated = GFROR13(next);
        *seed = rotated;
        return rotated % range;
    }
protected:
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
};

// vtable padding helpers: V4/V16 declare 4/16 placeholder virtual slots
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
class CWorld { public:
    unsigned char _pad[0x20];
    CThingSearchTools* m_pSearchTools;          // +0x20
};
struct CIntelligentPointerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingCreatureBase>
    virtual void v00();
    CIntelligentPointerCreature(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerCreature& operator=(const CIntelligentPointerCreature& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); return *this; }
};

struct CAIStateGroup_MinionFindPersonalSpace : CAIStateGroupBase {
    CIntelligentPointerCreature PSpaceInvader;  // +0x14
private:
    bool IsSpaceInvader(const CThingCreatureBase& creature) const;  // 0x0092E890
public:
    CThingCreatureBase* GetCreature() const { return (CThingCreatureBase*)PBrain->PCreature; }
    virtual bool IsRunnable();
};

bool CAIStateGroup_MinionFindPersonalSpace::IsRunnable()
{
    if (IsSpaceInvader(*GetCreature())) {
        GetCreature()->PeekPos();                   // retail evaluates the position (result unused) before the static radius getter
        float radius = CThingCreatureBase::GetPersonalSpaceRadius();
        std::vector<CThingCreatureBase*> found;
        {
            CThingFilter_IsNot notSelf(*GetCreature());
            C2DBoxI box(GetCreature()->GetPos().ToC2DCoordI(), (long)radius);
            CWorld* world = &GetWorld();
            world->m_pSearchTools->GetAllThingsInRoughArea<CThingCreatureBase>(box, notSelf, found);
        }
        for (CThingCreatureBase** it = found.begin(); it != found.end(); ++it) {
            CThingCreatureBase* creature = *it;
            if (IsSpaceInvader(*creature)) {
                PSpaceInvader = CIntelligentPointerCreature(creature);
                return true;
            }
        }
    }
    return false;
}