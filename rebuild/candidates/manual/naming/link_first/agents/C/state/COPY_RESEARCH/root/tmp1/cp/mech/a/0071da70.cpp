// CTCHeroMorph::AddTattoo(long tattooDefIndex) -- look the tattoo item def up by global index and apply its tattoo sub-def: one that removes all tattoos clears the list; otherwise every existing tattoo covering an overlapping body area is erased and the def appended; then the morph is marked changed at the current world frame
// Leaf: ?AddTattoo@CTCHeroMorph@@QAEXJ@Z
//
// Retail 0x0071DA70, 340 bytes (+12 int3 padding, `ret 4`). Ego_r.pdb `?AddTattoo@CTCHeroMorph@@QAEXJ@Z` (the third AddTattoo
// overload; 0x0071D7C0 is AddTattoo(const CThing&)).
// Callees: CTCBase::GetDefinitionManager @ 0x006869D0, CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer*) @ 0x0042AF3C,
// CDefClassBase::GetSubDef<const CTattooDef>(CDefPointer*) const @ 0x005B1EFC, vector<CDefPointer>::clear() @ 0x00721600 and
// push_back(const CDefPointer&) @ 0x005B3325 (out of line here, inlined in 0x0071D7C0), erase(iterator) @ 0x00720810,
// CTCBase::GetWorld() const @ 0x00686A80 + static CWorld::GetWorldFrame @ 0x0049D870, the defs' virtual slot 1 on release.
// Shape: the AddTattoo(const CThing&) body with the item def fetched by index into a CDefPointer local (released last); the
// tattoo sub-def out pointer lives in the dead index slot; `this` is spilled to the frame for the loop (esi carries the copy).
// Layout: as 0x0071D7C0 (Tattoos +0x1c, FrameTattoosChanged +0x34, Changed +0x3d; CTattooDef RemovesAllTattoos +0x3c,
// CoversBodyAreaFlags +0x40, SpecificCoversBodyAreaFlags +0x48).
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the vector members and 0x005B1EFC are called by their own names.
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
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCLASS   // 0x0042AF3C as in Fable.exe
#define FABLE_RETAIL_BASE_OBJECT   // 0x0042AF3C as in Fable.exe
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY   // 0x0042AF3C as in Fable.exe
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // 0x0042AF3C as in Fable.exe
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

// GetDef<CThingBaseDef> (0x0042AF3C) keeps its stand-in body, as before: eight other landed rows also define it strongly.
void* FindDef(const CDefinitionManager* manager, long index);
void ReleaseDef(void* def);
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingBaseDef>(long index, CDefPointer<const CThingBaseDef>* out) const
{
    void* def = FindDef(this, index);
    if (!def)
        return false;
    void* old = *(void**)out;
    if (old != def) {
        if (old)
            ReleaseDef(old);
        *(void**)out = def;
    }
    return true;
}
#pragma auto_inline(on)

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

void CTCHeroMorph::AddTattoo(long tattoo_def_index)
{
    CDefPointer<const CThingBaseDef> tattoo_thing;
    if (GetDefinitionManager().GetDef(tattoo_def_index, &tattoo_thing)) {
        CDefPointer<const CTattooDef> tattoo;
        if (tattoo_thing->GetSubDef(&tattoo)) {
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
                Tattoos.push_back(tattoo_thing);
            }
            Changed = true;
            FrameTattoosChanged = PeekWorld().GetFrame();
        }
    }
}
