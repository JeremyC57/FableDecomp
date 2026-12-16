// CTCWife::OnCreate() -- fetch the hero-marriage def, then stagger the gift-culling timer with a world-random frame below the culling interval
// Leaf: ?OnCreate@CTCWife@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CEFE0, length 92 bytes (+ int3 padding).
// Callees: CTCBase::GetDefinitionManager() @ 0x006869D0 (the global definitions holder [0x013B8A1C]+0x20; manifest
// "_Cons_val<...>" is propagated), CDefClassBase::GetSubDef<CHeroMarriageDef> @ 0x006D3D00 (manifest
// "GetSubDef<CAICreatureWillPowerIndicatorDef>" is the propagated template name), CTCBase::GetPWorldSeed() @ 0x00686DA0
// ([0x013B8A1C]+0x2c; manifest "CViewBase::GetDisplayEngine", propagated), GFROR13 @ 0x00497890 (__fastcall).
// Ego_r.pdb: ?OnCreate@CTCWife@@UAEXXZ. Layout: engine/CTCWife.h PHeroMarriageDef +0x0c; past the GiftsReceived map the
// retail object sits 4 bytes below the PDB (12-byte retail map), so FrameLastCulledGiftsReceived is +0x88 (header +0x8c):
// the local model below carries the retail offsets. engine/CHeroMarriageDef.h FramesBetweenCullingOldGifts +0x50.
// The definitions holder keeps the hero-marriage defs' container at +0xd0 (as 0x004C79A0 returns).
// Shape: the definitions holder is a named local so its call precedes the `push edi` of the def pointer's address
// (a bare chain pushes the argument first); the def object is read into a local right after GetSubDef (ebx), its interval read after the seed call; the
// inline world-random step stores the LCG value then the rotated seed, then `if (range != 0) return seed % range; return 0;` (the
// zero case placed second; the early `return 0` polarity puts it first).
// Naming (wfr3 C26): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCHeroMarriageDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroMarriageDef@@@@@Z, the target's own self (was the
//   stand-in ?GetSubDef@CDefClassBase@@QAE_NPAUCDefPointer_CHeroMarriageDef@@@Z over row-local CDefClassBase / CDefPointer models).
//   CHeroMarriageDef is engine/CHeroMarriageDef.h's retail branch (FABLE_RETAIL_CTCWIFE_MARRY: CSubDefClassBase-derived,
//   FramesBetweenCullingOldGifts +0x50 as before).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWIFE_MARRY
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroMarriageDef.h"

long __fastcall GFROR13(unsigned long);   // 0x00497890

inline unsigned long WorldRandomRange(unsigned long& seed, unsigned long range)
{
    seed = seed * 0x24A1 + 0x24DF;
    seed = GFROR13(seed);
    if (range != 0)
        return seed % range;
    return 0;
}

class CGameDefinitionManager { public:
    unsigned char  _pad_00[0xd0];
    CDefClassBase* m_pMarriageDefs;                         // +0xd0
};

class CTCBase
{
protected:
    virtual ~CTCBase();   // +0x00 vptr (retail slot 0; the derived self is virtual, R11b)
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
    unsigned long* GetPWorldSeed() const;   // 0x00686DA0
};

class CTCWife : public CTCBase { public:                                            // retail layout (see above)
    void*                        ParentThing;               // +0x04
    bool                         ToBeRemoved;               // +0x08
    bool                         IsInGlobalUpdateTCs;       // +0x09
    CDefPointer<const CHeroMarriageDef> PHeroMarriageDef;   // +0x0c
    unsigned char                _pad_0x10[0x78];
    unsigned long                FrameLastCulledGiftsReceived;   // +0x88 (PDB +0x8c)
    virtual void OnCreate();
};

void CTCWife::OnCreate()
{
    const CGameDefinitionManager* definitions = (&GetDefinitionManager());
    definitions->m_pMarriageDefs->GetSubDef(&PHeroMarriageDef);
    const CHeroMarriageDef* def = PHeroMarriageDef.Get();
    unsigned long* seed = GetPWorldSeed();
    FrameLastCulledGiftsReceived = WorldRandomRange(*seed, def->FramesBetweenCullingOldGifts);
}