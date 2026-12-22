// CTCDExplosiveTrail::~CTCDExplosiveTrail() -- releases the explosive-trail def, destroys the ignore vector, the component-trap list and the target pointer, then ~CTCBase (tail jump)
// B_SH_SORT_SKELMORPH (2026-12-22): ComponentTraps is std::list<pair<CIntelligentPointer<CThing>, long> >, so the call binds ~_List_base 0x004DFB47 by its name. Bytes unchanged.
#include "fable_compiler.h"
#pragma optimize("s", on)
// Leaf: ??1CTCDExplosiveTrail@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E4045, length 56 bytes. Its only caller is the deleting destructor
// 0x004E4029 = slot 0 of vtable 0x01242B4C (CTCDExplosiveTrail, rtti-vtables.tsv), so the catalog label
// "CTCTargetingBase::~CTCTargetingBase" is propagated and rejected.
// Callees: the out-of-line vector<CIntelligentPointer<CThing>> destructor @ 0x004406D0, the list<pair<CIntelligentPointer
// <CThing>,long>> destructor @ 0x004DFB47 (manifest "CActiveFile::OnReadFinished" is propagated),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10, CTCBase::~CTCBase @ 0x00686830.
// Ego_r.pdb CTCDExplosiveTrail (0x3c): PTarget +0x0c, Timer +0x14, Terminated +0x18, ComponentTraps (list) +0x1c,
// ThingsToIgnore (vector) +0x28, PDef +0x38 -- the retail list is one sentinel pointer (4 bytes) and the retail vector
// 12 bytes, so ThingsToIgnore sits at +0x20 and PDef at +0x2c in retail.
// Shape: the ~CTCTargetingBase 0x004DA8B7 shape (no vtable store: `__declspec(novtable)`, size TU, inline def release
// with `and [..],0`), the containers destroyed by their out-of-line destructors.
class CThing;
class CBaseObject;

class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                     // +0x04
    bool    ToBeRemoved;                     // +0x08
    bool    IsInGlobalUpdateTCs;             // +0x09
    virtual ~CTCBase();                              // 0x00686830
};

struct CDefPointee {                         // counted def: count at +4, slot 1 destroys
    virtual void v00();
    virtual void Destroy();                  // slot 1 (+4)
    long m_refCount;                         // +0x04
};

struct CDefPointer {                         // CDefPointer<const CExplosiveTrailDef>
    CDefPointee* Object;
    FABLE_FORCEINLINE ~CDefPointer()
    {
        CDefPointee* def = Object;
        if (def) {
            if (--def->m_refCount == 0)
                def->Destroy();
            Object = 0;
        }
    }
};

class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
typedef std::list<std::pair<CIntelligentPointer<CThing>, long> > CComponentTrapList;   // ~_List_base 0x004DFB47; ~list expands

struct CThingPointerVector {                 // retail vector<CIntelligentPointer<CThing> >: first, last, end
    void* first;
    void* last;
    void* end;
    ~CThingPointerVector();                  // 0x004406D0
};

struct __declspec(novtable) CTCDExplosiveTrail : CTCBase {
    CIntelligentPointer<const CThing> PTarget;             // +0x0c
    long                Timer;               // +0x14
    bool                Terminated;          // +0x18
    CComponentTrapList  ComponentTraps;      // +0x1c
    CThingPointerVector ThingsToIgnore;      // +0x20
    CDefPointer         PDef;                // +0x2c
    ~CTCDExplosiveTrail();
};

CTCDExplosiveTrail::~CTCDExplosiveTrail()
{
}