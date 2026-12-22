// CTCHeroMorph::AddTattoo(const CThing& tattooThing) -- apply a tattoo item: a tattoo def that removes all tattoos clears the list; otherwise every existing tattoo covering an overlapping body area is erased and the item's def appended; then the morph is marked changed at the current world frame
// Leaf: ?AddTattoo@CTCHeroMorph@@QAEXABVCThing@@@Z
//
// Retail 0x0071D7C0, 372 bytes (+12 int3 padding, `ret 4`). Ego_r.pdb `?AddTattoo@CTCHeroMorph@@QAEXABVCThing@@@Z` (the first of the
// three AddTattoo overloads; 0x0071DA70 is AddTattoo(long)).
// Callees: CDefClassBase::GetSubDef<const CTattooDef>(CDefPointer*) const @ 0x005B1EFC, STLport `__copy(first, last, result,
// random_access_iterator_tag, long*)` @ 0x0071FA60 and `_Destroy(first, last, tag)` @ 0x005B26E9 (both `__fastcall`, the inlined
// erase(begin(), end()) of clear()), vector<CDefPointer>::erase(iterator) @ 0x00720810, `_M_insert_overflow` @ 0x005B3275 (the
// inlined push_back's growth path), CTCBase::PeekWorld() const @ 0x00686A80 + static CWorld::GetWorldFrame @ 0x0049D870, the defs'
// virtual slot 1 on release.
// Shape: clear() and push_back are inlined here (AddTattoo(long) calls their out-of-line copies); the copied CDefPointer for
// push_back is built in the dead `tattooThing` slot, which also homes the empty tag temporaries -- VC7.1 overlaps them only with
// same-TU `auto_inline(off)` bodies of the growth/copy/destroy templates that never read the tag. Inside the loop the sub-def out
// pointer is declared before the element copy, so the copy is released first.
// Layout: retail CTCHeroMorph (two 4-byte lists): Tattoos +0x1c, FrameTattoosChanged +0x34, Changed +0x3d (PDB +0x2c/+0x4c/+0x55);
// CTattooDef RemovesAllTattoos +0x3c, CoversBodyAreaFlags +0x40, SpecificCoversBodyAreaFlags +0x48 (Ego_r.pdb); CThing PDef +0x70.
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the vector members and 0x005B1EFC are called by their own names.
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
#define FABLE_RETAIL_SCRIPT_HERO_TATTOO_PASS33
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

inline const CThingBaseDef& CThing::PeekBaseDef() const { return *PBaseDef; }

static inline bool TattoosOverlap(const CTattooDef* a, const CTattooDef* b)
{
    long overlap = a->CoversBodyAreaFlags & b->CoversBodyAreaFlags;
    if (overlap == 0)
        return false;
    if (overlap == 8 && (a->SpecificCoversBodyAreaFlags & b->SpecificCoversBodyAreaFlags) == 0 &&
        a->SpecificCoversBodyAreaFlags != 0 && b->SpecificCoversBodyAreaFlags != 0)
        return false;
    return true;
}

void CTCHeroMorph::AddTattoo(const CThing& tattoo_thing)
{
    CDefPointer<const CTattooDef> tattoo;
    if (tattoo_thing.PeekBaseDef().GetSubDef(&tattoo)) {
        if (tattoo->RemovesAllTattoos) {
            Tattoos.clear();
        } else {
            for (std::vector<CDefPointer<const CThingBaseDef> >::iterator it = Tattoos.begin(); it != Tattoos.end();) {
                CDefPointer<const CTattooDef> other;
                CDefPointer<const CThingBaseDef> def = *it;
                if (def->GetSubDef(&other) && TattoosOverlap(&*other, &*tattoo))
                    it = Tattoos.erase(it);
                else
                    ++it;
            }
            Tattoos.push_back(tattoo_thing.GetPBaseDef());
        }
        Changed = true;
        FrameTattoosChanged = PeekWorld().GetFrame();
    }
}
