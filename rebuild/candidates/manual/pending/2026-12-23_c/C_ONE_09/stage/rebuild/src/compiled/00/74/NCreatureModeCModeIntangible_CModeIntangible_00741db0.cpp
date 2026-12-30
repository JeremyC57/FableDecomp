// NCreatureMode::CModeIntangible::CModeIntangible(CThing&, CCreatureActionBase*) -- CModeDragonBase(thing, "") then an untimed intangible phase (Timer -1, was damageable) holding the action to run on deactivation
// Leaf: ??0CModeIntangible@NCreatureMode@@QAE@AAVCThing@@PAVCCreatureActionBase@@@Z
// Respell (agent BEH57, 2026-12-07, R56-3): the made-up self ??0CModeIntangible@NCreatureMode@@QAE@PAVCThing@@PAVCCreatureActionBase@@@Z (CThing*) is the PDB
//   ??0CModeIntangible@NCreatureMode@@QAE@AAVCThing@@PAVCCreatureActionBase@@@Z (Ego_r + FableWin; CThing&): the parameter only, the base is still given the same pointer. Narrow
//   port on R37-2 / R51-C terms (local models unchanged; strict headers fail as at HEAD). Same bytes.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00741DB0, 224 bytes (`ret 8`). Vtables 0x012684E0 (NCreatureMode::CModeDragonBase,
// stored by its inline ctor) and 0x01268514 (NCreatureMode::CModeIntangible).
// Callees: CModeBase::CModeBase(CThing*) 0x0073EAC0; CCharString(const char*, long) 0x0099EBF0 (literal ""),
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10; operator new 0x00BFEA1A (the 12-byte count block);
// the count block's destroy routine 0x00668610 (stored, not called).
// Layout (PDB 0x44, matches retail): CModeDragonBase 0x30 (Filter +0x1c, PTarget +0x28), Timer +0x30, BossPhase +0x34,
// WasDamageable +0x38, PActionOnDeactivate +0x3c (CCountedPointer<CCreatureActionBase>).
// Shape: the group name is an implicit CCharString conversion temporary built BEFORE the base chain (it is the inline
// CModeDragonBase ctor's argument) and destroyed after it; the counted pointer's raw-pointer ctor is inline
// (object stored, block new'd only for a non-null action, as the landed 0x00695880).
#define FABLE_RETAIL_CMODEINTANGIBLE_VIRTUAL_DTOR
class CThing;
class CThingCreatureBase;
class CBaseObject;

class CCharStringData { public:
    const char*   m_pData;                 // +0  (CBasicString<char>::PData)
    unsigned long m_length;                // +4  (StringLength)
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    unsigned long GetLength() const { return m_pData == 0 ? 0 : m_pData->m_length; }
    const char* GetPString() const { return m_pData == 0 ? &NullChar : m_pData->m_pData; }
protected:    static const char NullChar;            // 0x0129AAF4
public:
};

class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long);   // 0x004014A0
};   // 0x004014A0: CRC

class C3DVector;
class CAnimFilterBase;
class CAnimateThing;
class CAnimationEntry;
enum EMovementType;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#include "engine/CAnimFilterBase.h"
class CAnimFilterOfGroup : public CAnimFilterBase { public:                // vtable 0x01267568
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    // slot 2: the implicit destructor, 0x0073E970
public:

    CCharString   Group;                   // +4
    unsigned long GroupCRC;                // +8
    CAnimFilterOfGroup(const CCharString& group)
        : Group()
    {
        Group = group;
        GroupCRC = CCRC::Calc(0, group.GetPString(), group.GetLength());
    }
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

// Shared header (editor ED2, 2026-12-23): CModeBase from engine/CTCCreatureModeManager.h, with the slots of the vtables; was a local class. The local
// CCharString stays: retail reads the literal "" (0x0122D70E) and NullChar (0x0129AAF4) here.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

class CCreatureActionBase;

// ~CModeBase as retail expands it (its copy 0x00739E20); the header holds the filter as bytes.
inline CTCCreatureModeManager::CModeBase::~CModeBase() { ((CAnimFilterOfGroup*)WeaponBasedFilter)->CAnimFilterOfGroup::~CAnimFilterOfGroup(); }

namespace NCreatureMode {

// The header engine/CModeDragonBase.h flattens the vptr into a `void*` member, so it cannot be a polymorphic
// base here; this local model keeps its layout (CModeBase 0x1c, Filter +0x1c, PTarget +0x28; 0x30 bytes).
struct CModeDragonBase : CModeBase {       // vtable 0x012684E0
    CAnimFilterOfGroup       Filter;       // +0x1c
    CIntelligentPointer<CThing> PTarget;   // +0x28
public:
    // slot 0: the implicit destructor, 0x00741D60
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00741D50
    virtual void OnActivate();                                                                 // slot 5  0x008E7290
    virtual void OnDeactivate();                                                               // slot 6  0x008E72B0
public:

    CModeDragonBase(CThing& thing, const CCharString& group)
        : CModeBase(thing)
        , Filter(group)
    {
    }
};

struct CModeIntangible : CModeDragonBase { // vtable 0x01268514
    long                                  Timer;               // +0x30
    long                                  BossPhase;           // +0x34
    bool                                  WasDamageable;       // +0x38
    CCountedPointer<CCreatureActionBase>  PActionOnDeactivate; // +0x3c
public:
    // slot 0: the implicit destructor, 0x00741EB0
    virtual unsigned long GetType() const;                                                     // slot 1  0x00741EA0
    virtual void FrameUpdate();                                                                // slot 3  0x008E7600
    virtual void OnActivate();                                                                 // slot 5  0x008E7390
    virtual void OnDeactivate();                                                               // slot 6  0x008E74F0
public:

    CModeIntangible(CThing& thing, CCreatureActionBase* actionOnDeactivate);
};

CModeIntangible::CModeIntangible(CThing& thing, CCreatureActionBase* actionOnDeactivate)
    : CModeDragonBase(thing, "")
    , Timer(-1)
    , WasDamageable(true)
    , PActionOnDeactivate(actionOnDeactivate)
{
}

}
