// CAIStateGroup_TavernServer::PutDownJug() -- put the empty jug down on the bar (PUT_EMPTY_JUG_ON_BAR, mode 0x29)
// Leaf: ?PutDownJug@CAIStateGroup_TavernServer@@QAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// and free the bar point; on success clear the jug's holder component, forget the jug and the serving point.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00967A20, length 288 bytes.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CCreatureAction_PutDownThingAtTable
// (CThingCreatureBase&, const CCharString&, NCreatureMode::EMode) @ 0x00842A20 (Ego_r.pdb 0x0051CF60 / FableWin.pdb 0x01DE2520; NF95 q11253), AIAction_PerformActionAndWait @ 0x0097DB70, ~CCreatureActionBase
// @ 0x00693EF0, CAIStateGroup_TavernKeeper::FreeBarPoint @ 0x00967110, CBaseIntelligentPointer GetPItem/ctor/SetPItem/
// dtor (PJug; null temporary vtable 0x0125A858), CVectorMap::LowerBound @ 0x0040F020 (0xBB = bit 27 of +0x34).
// Shape: CCreatureAction_PutDownJug (vtable 0x012964DC) is a derived action whose inline constructor builds the
// animation-name CCharString as an IMPLICIT conversion temporary inside its base mem-initializer (built before
// any argument push) (so the string dies BEFORE the derived vtable store);
// the action is a named local in its own block with the `!= 2` result in bl across its destructor and FreeBarPoint.
// Engine header names (rebuild/include/engine/CAIStateGroup_TavernServer.h; flattened base, modelled locally).
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// NF134 (2026-11-20, q5021): AIAction_PerformActionAndWait 0x0097DB70 respelled in place onto the row-local CAIStateGroupBase as the PDB
//   ?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z (Ego_r.pdb 0x00848940 + FableWin.pdb
//   0x02892570: protected, const CCreatureActionBase&, EAIActionReturn; engine/fable_ai_action_enums.h); was the derived stand-in
//   ?AIAction_PerformActionAndWait@CAIStateGroup_TavernServer@@QAEJPAVCCreatureActionBase@@_N@Z.
// Class (account C, 2026-12-25): the shared headers in place of the local action classes; the class table 0x012964DC has retail's 70 slots.
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound (this TU's copy) -- the inlined
// GetInterface<T>() shape of the landed AI bodies (hit path: lookup result; miss path: the never-written slot).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_DRINK_FIXTURE_PASS27
#define FABLE_RETAIL_CCREATUREACTION_PUTDOWNJUG_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CVectorMap.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_PutDownJug.h"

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

#include "engine/fable_ai_action_enums.h"
class CCreatureActionBase;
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
protected:
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool interruptible);   // 0x0097DB70
};

struct CTCJugHolder {                               // interface 0xBB on the jug
    unsigned char _pad[0x0c];
    CThing* m_pHolder;                              // +0x0c
};
struct CIntelligentPointerObject : CBaseIntelligentPointer {   // CIntelligentPointer<CThingObject> (vtable 0x0125A858)
    virtual void v00();
    CIntelligentPointerObject(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerObject& operator=(const CIntelligentPointerObject& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); return *this; }
};

struct CAIStateGroup_TavernServer : CAIStateGroupBase {
    CIntelligentPointerObject PJug;                 // +0x14
    CBaseIntelligentPointer PBar;                   // +0x1c
    CBaseIntelligentPointer PTable;                 // +0x24
    CBaseIntelligentPointer PTankard;               // +0x2c
    CBaseIntelligentPointer PPub;                   // +0x34
    long JugIndex;                                  // +0x3c
    long ServingActionPointIndex;                   // +0x40
    void FreeBarPoint();                            // 0x00967110
    bool PutDownJug();
};

bool CAIStateGroup_TavernServer::PutDownJug()
{
    CThingCreatureBase* creature = (CThingCreatureBase*)PBrain->PCreature;
    bool failed;
    {
        CCreatureAction_PutDownJug action(*creature);
        failed = AIAction_PerformActionAndWait(action, false) != 2;
    }
    FreeBarPoint();
    if (failed)
        return false;
    if (IS_THING_ALIVE(PJug)) {
        CThing* jug = ((CThing*)PJug.GetPItem());
        if (jug->HasTC(TCI_TAVERN_JUG)) {
            CTCJugHolder* holder;
            jug->GetTC(TCI_TAVERN_JUG, &holder);
            holder->m_pHolder = 0;
        }
    }
    PJug = CIntelligentPointerObject(0);
    ServingActionPointIndex = -1;
    return true;
}