// CTCHeroAttachableAppearanceModifiers::IsNaked() const -- true unless one of the worn type-2 appearance modifiers has an appearance-modifier sub-def with morph graphics
// Leaf: IsNaked
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706290, 215 bytes (plain `ret`).
// Label: the catalog row says CTCShop::GetName (propagated); the body sits between CTCHeroAttachableAppearanceModifiers
// members (0x00706040 UpdateHiddenModifiers, 0x00706370 RemoveAppearanceModifier), reads that class's AppearanceModifiers
// vector-of-vectors at +0x30, and its only caller is CGameScriptInterface::IsHeroNaked (0x0089B330), which fetches the hero's
// interface 0x5e component and calls it. Ego_r.pdb has `?IsNaked@CTCHeroAttachableAppearanceModifiers@@QBE_NXZ` (const,
// bool, no arguments) right after UpdateHiddenMaterials in that class's member block, so the name is the PDB's.
// Callees: CTCBase::GetDefinitionManager const @ 0x006869D0, CDefinitionManager::GetDef<CThingObjectDef>(long, CDefPointer<const ..>*)
// const @ 0x0042B040, CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const ..>*) const @ 0x0057FF92;
// the defs' virtual slot 1 (destroy on the last release).
// Layout (retail; the PDB's 16-byte containers are 12 here, as the landed IsWearingAppearanceModifier 0x00706000):
// AppearanceModifiers +0x30 (vector< vector<CModifierEntry{DefIndex, Rendered}> >, element 2 at +0x18); CAppearanceModifierDef
// MorphGraphics (CArray<CEntry>, 12-byte entries) data at +0x34/+0x38 (the CDefClassBase part keeps the PDB 0x28 bytes).
// Shape: both def pointers are zeroed together before the GetDef call; the three tests are one `&&` chain; each CDefPointer
// destructor is a null test plus the pointee's inline `if (--RefCount == 0) Destroy();`, duplicated on the early `return false`.
// GetDef and GetSubDef are same-TU noinline stand-in bodies that write only the out slot (the defs stay in esi/ecx and
// the worn-list pointer keeps ebx). The morph-graphics count is the CArray member's own size() (`this` = def + 0x34), so
// VC7.1 cannot use the dereference to drop the modifier's null test on the early-return path.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY       // the real template body in the home's size mode: this pick-any copy equals 0x0042B040
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY  // the same for 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY               // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29                              // MorphGraphics typed
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAppearanceModifierDef.h"
class CThingObjectDef : public CDefClassBase { public: };
class CGameDefinitionManager : public CDefinitionManager { public: };   // RTTI CGameDefinitionManager : CDefinitionManager
struct CModifierEntry {
    long DefIndex;
    bool Rendered;
};
struct CModifierVector {
    CModifierEntry* _Myfirst;
    CModifierEntry* _Mylast;
    CModifierEntry* _Myend;
    CModifierEntry* begin() const { return _Myfirst; }
    CModifierEntry* end() const { return _Mylast; }
};
struct CModifierVectorVector {
    CModifierVector* _Myfirst;
    CModifierVector* _Mylast;
    CModifierVector* _Myend;
    const CModifierVector& operator[](long i) const { return _Myfirst[i]; }
};
class CThing;
class CTCBase { public:                                  // the component base (members this row reads)
    virtual ~CTCBase();
    CThing* ParentThing;                                // +0x04
    bool ToBeRemoved;                                   // +0x08
    bool IsInGlobalUpdateTCs;                           // +0x09
    unsigned char _pad0a[2];
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
};
class CTCHeroAttachableAppearanceModifiers : public CTCBase { public:
    void* __vftable_0c;                                 // +0x0c secondary vptr
    unsigned long FrameLastChanged;                     // +0x10
    unsigned char Flags14[4];                           // +0x14 Changed / RecreatePrimitives / AppearanceModifiersLoaded
    unsigned char PrimHandles[0xc];                     // +0x18 vector<NGraphicAppearance::CPrimitive*>
    unsigned char HiddenMaterialNames[0xc];             // +0x24 set<CCharString>
    CModifierVectorVector AppearanceModifiers;          // +0x30
    bool IsNaked() const;
};

bool CTCHeroAttachableAppearanceModifiers::IsNaked() const
{
    const CModifierVector& worn = AppearanceModifiers[2];
    for (CModifierEntry* e = worn.begin(); e != worn.end(); ++e) {
        CDefPointer<const CThingObjectDef> def;
        CDefPointer<const CAppearanceModifierDef> modifier;
        if (GetDefinitionManager().GetDef(e->DefIndex, &def) && def->GetSubDef(&modifier) && modifier->MorphGraphics.GetNoGraphics() > 0)
            return false;
    }
    return true;
}

// Copies: VC7.1 writes the pick-any copies (??_G, templates) at the END of the TU, in the optimize mode that holds there. Retail's
// CDefPointer<const CAppearanceModifierDef>::SetDynamicCast (0x00592E9E) is a size-mode body, so the size mode is switched on after the row's own code.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
