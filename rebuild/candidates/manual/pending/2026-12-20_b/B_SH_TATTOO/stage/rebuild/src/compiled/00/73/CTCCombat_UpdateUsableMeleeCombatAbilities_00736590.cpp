// CTCCombat::UpdateUsableMeleeCombatAbilities() -- rebuild the usable-ability list: clear it, then keep every ability def that is valid for the parent thing
// Leaf: ?UpdateUsableMeleeCombatAbilities@CTCCombat@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00736590, 176 bytes (plain `ret`).
// Callees: `__fastcall _Move(first, last, dest, tag, bool)` @ 0x00737CF0 and `__fastcall _Destroy(first, last, tag)` @ 0x00738C20
// for CDefPointer<const CMeleeCombatAbilityDef> (the inline VC6-era `erase(begin(), end())`; the latter labelled with another
// instantiation's name), CMeleeCombatAbilityDef::IsAbilityValid(CThing*) @ 0x008E7040, the vector's _M_insert_overflow
// @ 0x00739BC0 (manifest "std::vector_insert_CCountedPointer"), the def's virtual slot 1 on the last release.
// Layout: local model (engine/CTCCombat.h is Ego_r.pdb with 16-byte vectors): AbilityList +0x2c, UsableAbilityList +0x38.
// Shape: clear() and push_back() are inline members of the vector (`lea edi,[ebx+38h]` as their `this`); clear is
// `_Move(last, last, first)` + `_Destroy(kept, last)` + `last = kept` with no empty test; each element is copied into a
// CDefPointer local (add-ref, null-tested) whose address push_back passes on; the empty tags share the high byte of the
// frame word below it; the source end is re-read every pass; the parent thing is read into a named local before the
// IsAbilityValid call (eax push like retail; the direct member argument goes through ecx). The same-TU
// _M_insert_overflow body (auto_inline off) keeps the def in esi.
// B_SH_TATTOO (2026-12-22): the two lists are the shared std::vector<CDefPointer<const CMeleeCombatAbilityDef> > of engine/CTCCombat.h; the row-local vector and its helper bodies are gone (the layout and same-TU notes above describe them). IsAbilityValid takes const CThing&, as in both PDBs. Leaf unchanged.
#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_ISABILITYVALID
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF346: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_FLOURISH
#define FABLE_RETAIL_CTCCOMBAT_ABILITYLIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefClassBase.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CTCCombat.h"

void CTCCombat::UpdateUsableMeleeCombatAbilities()
{
    UsableAbilityList.clear();
    for (std::vector<CDefPointer<const CMeleeCombatAbilityDef> >::iterator it = AbilityList.begin(); it != AbilityList.end(); ++it) {
        const CDefPointer<const CMeleeCombatAbilityDef> ability(*it);
        CThing* parent = ParentThing;
        if (ability->IsAbilityValid(*parent))
            UsableAbilityList.push_back(ability);
    }
}
