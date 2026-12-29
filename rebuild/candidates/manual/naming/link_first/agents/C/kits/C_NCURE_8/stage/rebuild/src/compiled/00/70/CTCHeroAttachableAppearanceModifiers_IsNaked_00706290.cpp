// CTCHeroAttachableAppearanceModifiers::IsNaked() const -- true unless one of the worn type-2 appearance modifiers has an appearance-modifier sub-def with morph graphics
// Leaf: ?IsNaked@CTCHeroAttachableAppearanceModifiers@@QBE_NXZ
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
// Model: the shared engine/CTCHeroAttachableAppearanceModifiers.h (FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ISNAKED declares this member). The morph-graphics count is the CArray member's own size() (`this` = def + 0x34), so
// VC7.1 cannot use the dereference to drop the modifier's null test on the early-return path.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29                              // MorphGraphics typed
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CThingObjectDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ISNAKED
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

bool CTCHeroAttachableAppearanceModifiers::IsNaked() const
{
    const std::vector<CModifierEntry>& worn = AppearanceModifiers[APPEARANCE_CLOTHING];
    for (std::vector<CModifierEntry>::const_iterator e = worn.begin(); e != worn.end(); ++e) {
        CDefPointer<const CThingObjectDef> def;
        CDefPointer<const CAppearanceModifierDef> modifier;
        if (GetDefinitionManager().GetDef(e->DefIndex, &def) && def->GetSubDef(&modifier) && modifier->MorphGraphics.GetNoGraphics() > 0)
            return false;
    }
    return true;
}

// Copies: VC7.1 writes the pick-any copies (??_G, templates) at the END of the TU, in the optimize mode that holds there. Retail's
// CDefPointer<const CAppearanceModifierDef>::SetDynamicCast (0x00592E9E), Release and ~CDefPointer (0x00485033, 0x0048550C), GetDef (0x0042B040) and GetSubDef (0x0057FF92) are size-mode bodies, so the size mode is switched on after the row's own code.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
