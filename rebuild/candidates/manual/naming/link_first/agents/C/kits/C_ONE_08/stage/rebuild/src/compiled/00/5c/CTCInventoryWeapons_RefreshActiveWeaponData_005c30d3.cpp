// CTCInventoryWeapons::RefreshActiveWeaponData() -- re-applies the base inventory's per-item data update to each active weapon (melee, then ranged) that is still alive
// Leaf: ?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C30D3, 71 bytes.
// Callees: IS_THING_ALIVE<CIntelligentPointer> @ 0x004CC340 (`__fastcall`, pointer in ecx), CBaseIntelligentPointer::GetPItem
//          @ 0x00A01B50, the base inventory's per-item update @ 0x005BF414 (takes the CThing*, checks its interface 0x1A;
//          manifest label "CTCInventoryStats::BuildRenownString" is propagated -- name here descriptive).
//
// Shape: two identical blocks, each forming the pointer's address once (`lea edi,[esi+134h]` / `lea edi,[esi+141h]`) for
// both the liveness test and GetPItem; the item is pushed before `mov ecx,esi`. Size TU (`#pragma optimize("s", on)`).
// PActiveMeleeWeapon / PActiveRangedWeapon are PDB +0x14C / +0x159, retail +0x134 / +0x141 (unaligned in both).
// Local model (no engine header for CTCInventoryWeapons).
//   engine/CIntelligentPointer.h (members CIntelligentPointer<CThing>, the Ego_r.pdb member type) and the IS_THING_ALIVE template
//   declaration (the out-of-line instance 0x004CC340, as the landed CTCInventoryWeapons rows declare it): the liveness tests bind the
//   FableWin.pdb ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z. Other row-local
//   models unchanged (in place).
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "engine/CTCInventoryWeapons.h"

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340

void CTCInventoryWeapons::RefreshActiveWeaponData() const
{
    CTCInventoryWeapons* self = const_cast<CTCInventoryWeapons*>(this);
    if (IS_THING_ALIVE(PActiveMeleeWeapon))
        self->UpdateItemStatsForThing(*PActiveMeleeWeapon.Get());
    if (IS_THING_ALIVE(PActiveRangedWeapon))
        self->UpdateItemStatsForThing(*PActiveRangedWeapon.Get());
}
