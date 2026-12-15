// Leaf: ?IsRunnable@CAIStateGroup_IceTrollIcicleAssault@@MAE_NXZ
// CAIStateGroup_IceTrollIcicleAssault::IsRunnable() -- runnable against the targeting AI's living target when the boss is ready for a phase change, or when the target is beyond the snow troll def's ice-trail distance limit in XY; caches the target
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00961FB0, length 451 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined lookups: 8 = CTCTargetingAI, 0xAD = CTCBoss), CTCTargetingAI virtual
// slot 29 (+0x74, the current target), CTCBoss::IsReadyForPhaseChange @ 0x007AEE90, CIntelligentPointer<CThing>(CThing*) @
// 0x004A96F0 (twice), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
// CDefClassBase::GetSubDef<CSnowTrollDef> @ 0x008C7A70, the def class's and the def's virtual slot 1 (count release),
// CThing::GetPos @ 0x004C73D0 (twice).
// Globals: 0.0f @ 0x0122DEDC.
// Shape: the targeting lookup is the zero-preloaded out pointer (the dead zero store stays at entry); the def class is a
// by-value counted temporary released after the `&&`; GetSubDef is a same-TU auto_inline(off) stand-in (accepted precedent
// 0x0092C070 / 0x007E4B60) so the def stays in edi; operator= is a __forceinline SetPItem(other.GetPItem()).
// Layout: Ego_r.pdb CAIStateGroup_IceTrollIcicleAssault (PTarget +0x14); CSnowTrollDef::IceTrailDistanceLimit +0x5c
// (Ego_r.pdb); the creature's counted def class at +0x70. The engine header flattens the base, so the model is local.
// Name fix (PLAN3 S2_SUBDEF): the callee 0x008C7A70 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCSnowTrollDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSnowTrollDef@@@@@Z
//   (was the row-local ?GetSubDef@CDefClassBase@@QBE_NPAUCDefPointerSnowTroll@@@Z with a same-TU stand-in body). The def side moves onto the shared headers with the witness
//   0x008D7630 / 0x00961CA0's opt-ins: engine/CSnowTrollDef.h (FABLE_RETAIL_CSNOWTROLLDEF), engine/CDefPointer.h and the visible out-of-line body (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE), which keeps the def in a
//   register as the stand-in did. Its pick-any COMDAT is object-identical to the home 0x008C7A70's and the witness's. The rest of the landed
//   model is unchanged, except the +0x70 word, now typed as the shared def pointer (the stand-in notes above describe the HEAD text).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CSnowTrollDef.h"
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x1c];
    CDefPointer<const CThingBaseDef> PBaseDef;  // +0x70
    unsigned char _pad74[0x1d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    const C3DVector& GetPos() const;       // 0x004C73D0
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};

class CBaseObject;
struct CBaseIntelligentPointer {                // 8 bytes: vptr + the pointee link
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    void SetPItem(CBaseObject*a0);          // 0x00A01B90
    CBaseObject* GetPItem() const;                   // 0x00A01B50
};
struct CIntelligentPointer : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointer(CThing* thing);         // 0x004A96F0
    FABLE_FORCEINLINE CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); return *this; }
};


class CTCTargetingAI { public:                         // interface 8
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual CThing* GetPTarget();               // slot 29 (+0x74)
};
class CTCBoss { public:                                // interface 0xAD
    bool IsReadyForPhaseChange() const;         // 0x007AEE90
};

class CAIBrain { public:
    virtual void v00();
    unsigned char _pad[0x14];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated, Priority, Enabled, _pad13;
};

struct CAIStateGroup_IceTrollIcicleAssault : CAIStateGroupBase {
    CIntelligentPointer PTarget;                // +0x14
    protected:
    virtual bool IsRunnable();
    public:
};

bool CAIStateGroup_IceTrollIcicleAssault::IsRunnable()
{
    CTCTargetingAI* targeting = 0;
    if (PBrain->PCreature->GetInterface(&targeting, 8)) {
        CThing* target = targeting->GetPTarget();
        if (target != 0 && !(target->m_flags91 & 1)) {
            CThing* creature = PBrain->PCreature;
            if (creature->HasTC(0xad) && creature->GetTC<CTCBoss>(0xad)->IsReadyForPhaseChange()) {
                PTarget = target;
                return true;
            }
            CDefPointer<const CSnowTrollDef> def;
            bool hasLimit = PBrain->PCreature->GetPBaseDef()->GetSubDef(&def) && def->IceTrailDistanceLimit > 0.0f;
            if (hasLimit) {
                const C3DVector& me = PBrain->PCreature->GetPos();
                const C3DVector& him = target->GetPos();
                float dx = him.X - me.X;
                float dy = him.Y - me.Y;
                float limit = def->IceTrailDistanceLimit;
                if (dx * dx + dy * dy > limit * limit) {
                    PTarget = target;
                    return true;
                }
            }
        }
    }
    return false;
}