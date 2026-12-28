// CTCHeroAttachableAppearanceModifiers::OnCreate() -- applies the creature def's initial appearance modifiers (unless already loaded) plus the horns, then uploads the change
// Leaf: ?OnCreate@CTCHeroAttachableAppearanceModifiers@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007079E0, 234 bytes; vtable 0x01264F0C slot 4 (catalogued "vfunc_4";
// slot 4 of the CTCBase vtables is OnCreate).
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815 (landed),
//          CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier(long) @ 0x00706880 (per def entry, then the
//          horns), CCharString::CCharString(const char*, long) @ 0x0099EBF0, CTCBase::GetDefinitionManager() @ 0x006869D0,
//          CDefinitionManager::GetDefGlobalIndexFromName(const CCharString&) @ 0x009AD410, ~CCharString @ 0x0099EAE0,
//          UpdateHiddenModifiers @ 0x00706040, UpdateHiddenMaterials @ 0x00706510, UpdateGraphics @ 0x007070D0,
//          NGraphicAppearance::CTCGraphicAppearance::SetAsChanged(ulong) @ 0x004BF9E0, CTCBase::PeekWorld() const
//          @ 0x00686A80, CWorld::GetWorldFrame() @ 0x0049D870 (static).
// Shape: the thing's def is read into a local before the CDefPointer sub-def local (zeroed, filled by GetSubDef) whose
// destructor releases it (the def stays in edi for the loop and the null-tested release); the loop re-reads the
// vector bounds after every call. The horns go through a block-scoped CCharString in the `push ecx` frame word.
// `Changed = true` followed by the inlined UploadChangesToGraphics (the landed FrameUpdate 0x00707AD0 body) keeps
// the bit store/test pair; FrameLastChanged is stamped last.
// Layout: the landed FrameUpdate model (retail 12-byte containers; engine/CTCHeroAttachableAppearanceModifiers.h
// carries PDB offsets): bit-field byte +0x14 {Changed, RecreatePrimitives, AppearanceModifiersLoaded},
// FrameLastChanged +0x10; CCreatureDef::InitialAppearanceModifiers +0x54 (PDB +0x58).
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"


namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    void SetAsChanged(unsigned long flags);          // 0x004BF9E0
};
}

class CThing { public:
    unsigned char _pad00[0x64];
    NGraphicAppearance::CTCGraphicAppearance* PTCGraphicAppearance;   // +0x64
    unsigned char _pad68[0x08];
    CDefClassBase* PDef;                             // +0x70 CDefPointer<const CThingDef>::Object
};

class CWorld { public:
    static long __fastcall GetFrame();                     // 0x0049D870
};

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCHeroAttachableAppearanceModifiers stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCHeroAttachableAppearanceModifiers : public CTCBase { public:
    void*         __vftable_0c;                      // +0x0c secondary vptr
    unsigned long FrameLastChanged;                  // +0x10
    bool Changed : 1;                                // +0x14 bit 0
    bool RecreatePrimitives : 1;                     // +0x14 bit 1
    bool AppearanceModifiersLoaded : 1;              // +0x14 bit 2

    void AddAppearanceModifier(long defIndex);       // 0x00706880
    private:
    void UpdateHiddenModifiers();
    public:
                    // 0x00706040
    private:
    void UpdateHiddenMaterials();
    public:
                    // 0x00706510
    private: void UpdateGraphics(); public:          // 0x007070D0   // naming step 3: ?UpdateGraphics@CTCHeroAttachableAppearanceModifiers@@AAEXXZ (PDB access/const)
    void UploadChangesToGraphics()
    {
        if (Changed) {
            Changed = false;
            UpdateHiddenModifiers();
            UpdateHiddenMaterials();
            UpdateGraphics();
            ParentThing->PTCGraphicAppearance->SetAsChanged(15);
        }
    }
    void OnCreate();
};

void CTCHeroAttachableAppearanceModifiers::OnCreate()
{
    if (!AppearanceModifiersLoaded) {
        const CDefClassBase* thingDef = ParentThing->PDef;
        CDefPointer<const CCreatureDef> def;
        if (thingDef->GetSubDef(&def)) {
            for (unsigned long i = 0; i < def->InitialAppearanceModifiers.size(); ++i)
                AddAppearanceModifier(def->InitialAppearanceModifiers[i]);
        }
    }
    {
        CCharString horns("OBJECT_HERO_HORNS", -1);
        AddAppearanceModifier(GetDefinitionManager().GetDefGlobalIndexFromName(horns));
    }
    Changed = true;
    UploadChangesToGraphics();
    FrameLastChanged = PeekWorld().GetFrame();
}