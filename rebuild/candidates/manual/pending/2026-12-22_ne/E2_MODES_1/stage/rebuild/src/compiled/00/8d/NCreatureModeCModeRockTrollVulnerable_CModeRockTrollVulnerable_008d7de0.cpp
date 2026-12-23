// NCreatureMode::CModeRockTrollVulnerable::CModeRockTrollVulnerable(CThing*) -- creature-mode ctor over CModeBase: filter at +0x20, owner at +0x2c
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D7DE0.
// Leaf: ??0CModeRockTrollVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeRockTrollVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeRockTrollVulnerable@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Label correction: the catalog row says CModeCreatureIsProjectile, but the vtable store 0x01285774 is NCreatureMode::CModeRockTrollVulnerable (rtti-vtables.tsv); the base is CModeBase @ 0x0073EAC0.
// Shared shape (same family as the landed CModeBerserk ctor @ 0x007409C0): the base constructor
// @ 0x0073EAC0 runs with the owner, the class vtable (0x01285774) is installed, then the
// CAnimFilterOfGroup member at +0x20 (vtable 0x01267568) is built from an implicit CCharString
// conversion temporary of the literal @ 0x0122D70E: its inline ctor default-constructs the string
// (0x0099E4B0), assigns the name (0x0099EFB0) and stores the CRC (0x004014A0, __fastcall
// seed/data/length; the empty literal 0x0129AAF4 when the string has no block). The temporary dies
// (0x0099EAE0) before the remaining initialisers run.
class CThing;

class CCharStringData { public:
    const char* m_pData;                   // +0
    unsigned long m_length;                // +4
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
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
class CAnimFilterOfGroup : public CAnimFilterBase { public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    // slot 2: the implicit destructor, 0x0073E970
public:

    CCharString m_string;                  // +4
    unsigned long m_hash;                  // +8
    CAnimFilterOfGroup(const CCharString& name)
        : m_string()
    {
        m_string = name;
        const char* data;
        unsigned long length;
        if (name.m_pData == 0) {
            length = 0;
            data = "";
        }
        else {
            length = name.m_pData->m_length;
            data = name.m_pData->m_pData;
        }
        m_hash = CCRC::Calc(0, data, length);
    }
};

// Shared header (editor ED2, 2026-12-23): CModeBase from engine/CTCCreatureModeManager.h, with the slots of the vtables; was a local class. The local
// CCharString stays: retail reads the literal "" (0x0122D70E) and NullChar (0x0129AAF4) here, and the row's own proof names both by the literal.
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

namespace NCreatureMode {

struct CModeRockTrollVulnerable : CModeBase {
    unsigned long RecoveryCount;             // +0x1c (not touched by the ctor)
    CAnimFilterOfGroup m_animFilter;       // +0x20
    CThing* m_pOwner;                      // +0x2c
public:
    // slot 0: the implicit destructor, 0x008E36B0
    virtual unsigned long GetType() const;                                                     // slot 1  0x008E3690
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D6F20
    virtual void FrameUpdate();                                                                // slot 3  0x008E0990
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x008E36A0
    virtual void OnActivate();                                                                 // slot 5  0x008DE6A0
    virtual void OnDeactivate();                                                               // slot 6  0x008D6840
public:

    CModeRockTrollVulnerable(CThing& thing);
};

CModeRockTrollVulnerable::CModeRockTrollVulnerable(CThing& thing)
    : CModeBase(thing)
    , m_animFilter("")           // literal @ 0x0122D70E (masked)
    , m_pOwner(&thing)
{
}

}
