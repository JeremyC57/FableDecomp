// CTCHeroMorph::AddTattoo(CDefPointer<const CThingBaseDef>& def) -- add a tattoo item to the hero: a "removes all tattoos" def clears the list, otherwise every worn tattoo whose body area clashes with the new one is taken off and the new def appended; either way the morph is marked changed at the current world frame
// Grade: RELOCATION_MATCH (header ctor landed 2026-10-31; was PENDING HEADER) (retry wave 2 sec2b): on engine/CDefPointer.h with the real GetSubDef<CTattooDef> body (landed 0x005B1EFC) as a noinline explicit specialization and the Tattoos vector taken through a named reference for the clash loop (this in ebx, iterator in ebp; was 299v300 ebx/ebp swap). Graded RELOCATION_MATCH with the header text inlined plus `CDefPointer(ENullDef) : Object(0) { }` (hdr/0071d940.verify.cpp); this file compiles once the header declares that ctor. Test: hdr/0071d940.test.cpp PASS
// Leaf: ?AddTattoo@CTCHeroMorph@@QAEXAAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z
//
// Retail 0x0071D940, 304 bytes incl. padding (`ret 4`). Ego_r.pdb
// `?AddTattoo@CTCHeroMorph@@QAEXAAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z` (of the three overloads, the CDefPointer one).
// Callees: CDefClassBase::GetSubDef<CTattooDef>(CDefPointer<const CTattooDef>*) const @ 0x005B1EFC (catalog label
// "GetSubDef<CAbilityDef>" is a byte-twin propagation), SGI `__copy(first, last, result, const random_access_iterator_tag&,
// long*)` @ 0x0071FA60 and `_Destroy_range(first, last, const allocator&)` @ 0x005B26E9 (both /Gr `__fastcall`; the
// inlined clear(), tag and allocator temporaries homed in the dead `def` slot; labels "_Move<CMeleeCombatAbilityDef>" and
// "_Destroy_range<CFlash>" are propagated), vector<CDefPointer<const CThingBaseDef>>::erase(iterator) @ 0x00720810 (landed),
// ::push_back(const CDefPointer&) @ 0x005B3325 (out of line), CTCBase::GetWorld() const @ 0x00686A80, CWorld::GetFrame()
// @ 0x0049D870 (a static: the GetWorld call is still emitted), the defs' slot 1 on release.
// Layout: retail CTCHeroMorph Tattoos +0x1C (12-byte vector), FrameTattoosChanged +0x34, Changed +0x3D; CTattooDef
// RemovesAllTattoos +0x3C, CoversBodyAreaFlags +0x40, SpecificCoversBodyAreaFlags +0x48.
// Shape: two tattoos clash when their CoversBodyAreaFlags overlap, unless the overlap is exactly 8 and both carry
// disjoint, non-zero specific flags; each worn def is copied into a counted local (add-ref) before its own GetSubDef.
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the vector members and 0x005B1EFC are called by their own names.
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTCHEROMORPH_TATTOO_CHANGE_MEMBERS
#define FABLE_RETAIL_CTCHEROMORPH_ADDTATTOO
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CTCHeroMorph_SerialiseOwners.h"

void CTCHeroMorph::AddTattoo(CDefPointer<const CThingBaseDef>& def)
{
    CDefPointer<const CTattooDef> tattoo(NULL_DEF);
    if (def->GetSubDef(&tattoo)) {
        if (tattoo->RemovesAllTattoos) {
            Tattoos.clear();
        } else {
            std::vector<CDefPointer<const CThingBaseDef> >& tattoos = Tattoos;
            for (std::vector<CDefPointer<const CThingBaseDef> >::iterator it = tattoos.begin(); it != tattoos.end(); ) {
                CDefPointer<const CTattooDef> worn(NULL_DEF);
                CDefPointer<const CThingBaseDef> wornDef = *it;
                long overlap;
                if (wornDef->GetSubDef(&worn) &&
                    (overlap = worn->CoversBodyAreaFlags & tattoo->CoversBodyAreaFlags) != 0 &&
                    (overlap != 8 ||
                     (worn->SpecificCoversBodyAreaFlags & tattoo->SpecificCoversBodyAreaFlags) != 0 ||
                     worn->SpecificCoversBodyAreaFlags == 0 || tattoo->SpecificCoversBodyAreaFlags == 0))
                    it = tattoos.erase(it);
                else
                    ++it;
            }
            Tattoos.push_back(def);
        }
        Changed = true;
        FrameTattoosChanged = PeekWorld().GetFrame();
    }
}
