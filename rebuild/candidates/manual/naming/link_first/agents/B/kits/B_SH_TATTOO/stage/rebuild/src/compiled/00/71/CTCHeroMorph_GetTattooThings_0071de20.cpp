// CTCHeroMorph::GetTattooThings(vector<CDefPointer<const CThingBaseDef>>& things) const -- refill the caller's vector with the hero's tattoo thing defs
// Leaf: ?GetTattooThings@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071DE20, length 96 bytes. __fastcall, `ret 4`. Ego_r.pdb:
//         `?GetTattooThings@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@...@std@@@Z`.
// Callees: std::__copy<CDefPointer*> @ 0x0071FA60 (the erase), std::__destroy_aux<CDefPointer*> @ 0x005B26E9,
//          vector<CDefPointer<const CThingBaseDef> >::reserve @ 0x00721240,
//          std::__copy<const CDefPointer*, back_insert_iterator<...> > @ 0x00721F70 (returns the iterator through ecx).
// Identity: the manifest label "Tattoo_ApplyChanges" is wrong. `this` reads the vector at +0x1C (CTCHeroMorph::Tattoos,
//   Ego_r.pdb +0x2C: the two 12-byte lists before it are 4 bytes in retail -- the member the landed GetTattoos 0x0071DD50
//   reads); out-of-TU callers 0x005AD361 / 0x006D1691; it sits between GetTattoos 0x0071DD50 and UpdateTextureMorphs
//   0x0071DE80 in the CTCHeroMorph block.
// Shape: `things.clear(); things.reserve(Tattoos.size()); copy(Tattoos.begin(), Tattoos.end(), back_inserter(things));`
//   with STLport's clear = erase(begin(), end()) (`__copy_ptrs` -> the out-of-line counted __copy, `_Destroy` ->
//   out-of-line __destroy_aux) and copy -> __copy_aux -> the out-of-line random-access __copy; every empty tag and the
//   returned back_insert_iterator share the dead `things` argument slot. The __copy instances are a same-TU stand-in body
//   under auto_inline(off): with a declaration only VC7.1 gives the returned iterator its own frame word (`push ecx`).
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the vector parameter has its allocator, as in both PDBs.
#define FABLE_RETAIL_CTCHEROMORPH_TATTOOTHINGS
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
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

void CTCHeroMorph::GetTattooThings(std::vector<CDefPointer<const CThingBaseDef> >& things) const
{
    things.clear();
    things.reserve(Tattoos.size());
    std::copy(Tattoos.begin(), Tattoos.end(), std::back_inserter(things));
}
